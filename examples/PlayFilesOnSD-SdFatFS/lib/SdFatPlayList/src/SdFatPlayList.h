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


// can handle negative values!
int modulo(int a, int b); 

class fileFilter {
    std::vector<const char*> v_ext;
public:
        fileFilter() { init( {} ); }
        void init(const std::initializer_list<const char*> iLst) {
        v_ext.clear();
        v_ext.reserve(iLst.size());
        v_ext = iLst; 
    }

    bool operator()(File32& file) const;  
};

class SdFatPlayList {
    public:
    struct dir_t {
        dir_t(const char *p) : path(p) {}
        String path;
    };
    
    struct file_t {
        int dirs_index; 
        uint16_t fat_dir_index;
    #if SAVE_FNAMES
        String name;
        file_t(int di, uint16_t fdi, const char* n) : dirs_index(di), fat_dir_index(fdi), name(n) {}
    #else
        file_t(int di, uint16_t fdi) : dirs_index(di), fat_dir_index(fdi) {}
    #endif
    };
    std::vector<dir_t> dirs;
    std::vector<file_t> files;
    
    fileFilter is_valid_File;
    File32 cur_dir;
    File32 cur_dirfile;
    String cur_path;
    const char* name(File32& f, bool add_dirslash = false);
  
public:
    SdFatPlayList() {}
    void setFileFilter(const std::initializer_list<const char*> iLst_ext = { });
    int createPlayList(const char *path, uint8_t levels = 0);
    const char* getFilePathAtIdx(size_t idx); 
};
