#ifndef __SD_READ_WRITE_H
#define __SD_READ_WRITE_H

#include "SdFat.h"
#include "SPI.h"

// Pinos SPI do módulo microSD (barramento VSPI na ESP32 DevKit V1)
#define SD_SCK   26
#define SD_MISO  27
#define SD_MOSI  25
#define SD_CS    33

// Utilitários de sistema de arquivos usando SdFs (compatível com FAT32 e exFAT)
void listDir(SdFs &fs, const char * dirname, uint8_t levels);
void createDir(SdFs &fs, const char * path);
void removeDir(SdFs &fs, const char * path);
void readFile(SdFs &fs, const char * path);
void writeFile(SdFs &fs, const char * path, const char * message);
void appendFile(SdFs &fs, const char * path, const char * message);
void renameFile(SdFs &fs, const char * path1, const char * path2);
void deleteFile(SdFs &fs, const char * path);

#endif