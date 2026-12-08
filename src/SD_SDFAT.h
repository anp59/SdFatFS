 #pragma once
 
/*
 * MIT License
 *
 * Copyright (c) 2026 anp59
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "FS.h"
#include "SdFat.h"
#include "sd_defines.h"

namespace fs {
  class SDFATFS : public FS
  {
    public:
      SDFATFS(FSImplPtr impl);
      bool begin(SdCsPin_t csPin = SS, uint32_t maxSck = SD_SCK_MHZ(25));
      bool begin(SdSpiConfig spiConfig);
      void end();

      sdcard_type_t cardType();
      uint64_t cardSize() { return totalBytes(); }
      size_t numSectors();
      size_t sectorSize();
      uint64_t totalBytes();  // return (uint64_t)clusterCount() * (uint64_t)bytesPerCluster();
      uint64_t usedBytes();   // return (uint64_t)(clusterCount() - freeClusterCount()) * (uint64_t)bytesPerCluster();
      bool readRAW(uint8_t *buffer, uint32_t sector);
      bool writeRAW(uint8_t *buffer, uint32_t sector);
      SdFat &operator()();  // returns the internal SdFat-object - allow access, so users can mix SDFATFS & SdFat APIs
  };
}  // namespace fs

extern fs::SDFATFS SDF;

using namespace fs;
typedef fs::File SDFATFile;
typedef fs::SDFATFS SDFATFileSystemClass;
#define SDFATFSSystem SDF
