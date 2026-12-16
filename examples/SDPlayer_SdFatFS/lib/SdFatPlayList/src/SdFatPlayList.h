#include "Arduino.h"
#include "SdFat.h"
#include <vector>

#define SAVE_FNAMES 0

// If set SAVE_FNAMES (1), the base_name (of the full file path) will be stored in structure file_t.
// The dir_name (the directory component of the full file path) will allways be stored in structure dir_t.
// That means only once per directory, not for every file.
// If SAVE_FNAMES is not set (0), only the directory index of the file will be stored in file_t. This saves memory.
// The file name is determined as needed—in this case, in the getFilePathAtIdx() method. This saves time when building the complete playlist.
// for testing purposes: set to 1 to save the filename in files

// Benchmark results:
// SAVE_FNAMES 0: createPlayList() 54 directories with a total of 1098 files in approx. 308 ms
// SAVE_FNAMES 1: createPlayList() 54 directories with a total of 1098 files in approx. 675 ms

// handles negative values correct!
int modulo(int a, int b);

class fileFilter {
    std::vector<const char*> v_ext;

  public:
    fileFilter() { init({}); }
    void init(const std::initializer_list<const char*> iLst) {
        v_ext.clear();
        v_ext.reserve(iLst.size());
        v_ext = iLst;
    }
    bool operator()(File32& file) const;
};

class SdFatPlayList {
  private:
    struct dir_t {
        dir_t(const char* p, int fi, int fc) : path(p), files_index(fi), file_count(fc) {}
        String path;
        int    files_index; // index of the first file in the directory in files[]
        int    file_count;  // number of files in the directory
    };

    struct file_t {
        int      dirs_index;
        uint16_t fat_dir_index;
#if SAVE_FNAMES
        String name;
        file_t(int di, uint16_t fdi, const char* n) : dirs_index(di), fat_dir_index(fdi), name(n) {}
#else
        file_t(int di, uint16_t fdi) : dirs_index(di), fat_dir_index(fdi) {}
#endif
    };

    std::vector<dir_t>  dirs;
    std::vector<file_t> files;

    fileFilter is_valid_File;
    int        cur_pos;
    size_t     mixID;
    File32     cur_dir;
    File32     cur_dirfile;
    String     cur_path;

    const char* name(File32& f, bool add_dirslash = false);

  public:
    SdFatPlayList() : cur_pos(0), mixID(0), random_mode(false) {}
    void        setFileFilter(const std::initializer_list<const char*> iLst_ext = {});
    int         createPlayList(const char* path, uint8_t levels = 0);
    const char* filePathAtIdx(size_t idx);
    const char* nextFilePath(int offset, bool dirMode = false);
    int         curFilesPos() { return cur_pos; }
    int         curDirsPos() { return files[cur_pos].dirs_index; }
    void        printDirs(Stream* print);
    int         fileCount() { return files.size(); }
    int         dirCount() { return dirs.size(); }
    bool        random_mode;

  protected:
    int    scan(const char* path, uint8_t levels);
    size_t randomIndex(size_t pos, size_t nlim, int offset);

    // Author Ronald Ross Miller: https://github.com/RondeSC/Miller_Shuffle_Algo/tree/main (Apache License 2.0)
    uint32_t MillerShuffle_xlite32(uint32_t inx, uint32_t mixID, uint32_t nlim);
};
