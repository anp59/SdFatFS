#include "SdFatPlayList.h"

int modulo(int a, int b) {
    return a >= 0 ? a % b : (b - abs(a % b)) % b;
}

bool fileFilter::operator()(File32& file) const {
    const char* p;
    char        short_fn[13];
    int         len;
    if (file) {
        if (v_ext.empty()) return true;
        // the filefilter uses short filenames: only the first 3 characters of file extension will be tested
        len = file.getSFN(short_fn, sizeof(short_fn));
        while (len)
            if (short_fn[--len] == '.') {
                p = short_fn + len + 1;
                for (const char* ext : v_ext) {
                    if (strncasecmp(p, ext, 3) == 0) return true;
                }
            }
    }
    return false;
}

void SdFatPlayList::setFileFilter(const std::initializer_list<const char*> iLst_ext) {
    files.clear();
    dirs.clear();
    is_valid_File.init(iLst_ext);
}

const char* SdFatPlayList::name(File32& f, bool add_dirslash) {
    static char m_path[256 + 1];
    int         i = 0;
    if (add_dirslash) m_path[i++] = '/';
    m_path[i] = '\0';
    f.getName(m_path + i, sizeof(m_path) - i);
    return (const char*)m_path;
}

int SdFatPlayList::createPlayList(const char* path, uint8_t levels) {
    int file_count = scan(path, levels);
    mixID = random(file_count);
    return file_count;
}

int SdFatPlayList::scan(const char* path, uint8_t levels) {
    std::vector<String> sub_dirs;
    String              sub_dir_path;
    int                 dirs_index = dirs.size();
    int                 file_count = 0;             // count files of dir
    int                 files_index = files.size(); // index of the first file in directory

    if (!cur_dir.open(path)) {
        log_e("%s open failed", path);
        return 0;
    }
    while (cur_dir) {
        if (cur_dirfile.openNext(&cur_dir)) {
            if (!(cur_dirfile.isSystem() || cur_dirfile.isHidden())) { // hidden: filename starts with \.
                if (cur_dirfile.isDir()) {
                    if (levels) {
                        sub_dirs.emplace_back(name(cur_dirfile, !cur_dir.isRoot()));
                        log_d("subdirs.push: levels: %d, path: %s", levels, sub_dirs.back().c_str());
                    }
                } else {
                    if (is_valid_File(cur_dirfile)) {
#if SAVE_FNAMES
                        files.emplace_back(dirs_index, cur_dirfile.dirIndex(), name(cur_dirfile));
#else
                        files.push_back({dirs_index, cur_dirfile.dirIndex()});
#endif
                        file_count++;
                    }
                }
            }
            cur_dirfile.close();
        } else
            break;
    }
    cur_dir.close();
    if (file_count) dirs.emplace_back(path, files_index, file_count);
    if (levels) {
        for (auto e : sub_dirs) {
            (sub_dir_path = path) += e;
            log_d("call listDir: levels: %d, path: = %s, dirs_size = %d, files: %d", levels, sub_dir_path.c_str(), dirs.size(), files.size());
            createPlayList(sub_dir_path.c_str(), levels - 1);
        }
    }
    return files.size();
}

const char* SdFatPlayList::filePathAtIdx(size_t idx) {
    log_d("get: file[%d] - dirs[%d]", idx, files[idx].dirs_index);
    if (idx < files.size()) {
        cur_path = dirs[files[idx].dirs_index].path;
#if SAVE_FNAMES
        if (cur_path != "/") cur_path += '/';
        cur_path += files[idx].name;
#else
        if (cur_dir.open(cur_path.c_str())) {
            if (cur_dirfile.open(&cur_dir, files[idx].fat_dir_index)) {
                if (!cur_dir.isRoot()) cur_path += '/';
                cur_path += name(cur_dirfile);
                cur_dirfile.close();
            }
            cur_dir.close();
        }
#endif
        return cur_path.c_str();
    }
    return nullptr;
}

const char* SdFatPlayList::nextFilePath(int offset, boolean dirMode) {
    int dirs_idx;
    if (dirMode) {
        dirs_idx = files[cur_pos].dirs_index;
        dirs_idx = modulo(dirs_idx + offset, (int)dirs.size());
        cur_pos = dirs[dirs_idx].files_index;
    } else {
        cur_pos = random_mode ? randomIndex(cur_pos, files.size(), offset) : modulo(cur_pos + offset, (int)files.size());
    }
    return filePathAtIdx(cur_pos);
}

void SdFatPlayList::printDirs(Stream* print) {
    int i = 0;
    (*print).printf("**** Dirs ****\n");
    for (auto& e : dirs) { (*print).printf("dirs[%03d] %5d Files, file_index: %4d  %s\n", i++, e.file_count, e.files_index, e.path.c_str()); }
}

size_t SdFatPlayList::randomIndex(size_t pos, size_t nlim, int offset) {
    static size_t inx = 0;
    static size_t last_nlim = 0;
    if (last_nlim != nlim) {
        inx = 0;
        last_nlim = nlim;
    }
    if (!inx || offset) { // repeat cur_index if offset == 0, except first time
        pos = MillerShuffle_xlite32(inx++, mixID, nlim);
        if ((inx - 1) % nlim == 0) mixID++;
    }
    return pos;
}

uint32_t SdFatPlayList::MillerShuffle_xlite32(uint32_t inx, uint32_t mixID, uint32_t nlim) {
    const uint32_t p1 = 65521, p2 = 65537; // limits nlim to < 65536,	p2 > p1 (primezahl)
    uint32_t si, r1, r2, rx;
    mixID += 131 * (inx / nlim); // have inx overflow effect the mix
    si = (inx + mixID) % nlim;   // cut the deck
    r1 = mixID % p2;             // set of fixed randomizing values
    r2 = mixID % p1;
    rx = (mixID / nlim) % nlim + 1;
    // perform conditional multi-faceted mathematical spin-mixing  (average # of si recalcs performed is ~1.5)
    if (si % 3 == 0) si = (((int32_t)(si / 3) * p1 + r1) % ((nlim + 2) / 3)) * 3; // spin multiples of 3
    if (si % 2 == 0) si = (((int32_t)(si / 2) * p2 + r2) % ((nlim + 1) / 2)) * 2; // spin multiples of 2
    if (si < rx)
        si = ((int32_t)si * p2 + r1) % rx; // mix random half one way	// if nlim > 65636, si data type int64_t 
    else
        si = ((int32_t)(si - rx) * p1 + r2) % (nlim - rx) + rx; // and the other another
    return (uint32_t)si;                                        // return 'Shuffled' index
}