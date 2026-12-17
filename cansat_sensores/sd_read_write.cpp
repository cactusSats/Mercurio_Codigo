#include "sd_read_write.h"

void listDir(SdFs &fs, const char * dirname, uint8_t levels){
  Serial.printf("Listing directory: %s\n", dirname);

  FsFile root = fs.open(dirname);
  if(!root){
    Serial.println("Failed to open directory");
    return;
  }
  if(!root.isDirectory()){
    Serial.println("Not a directory");
    return;
  }

  FsFile file = root.openNextFile();
  while(file){
    char filename[64];
    file.getName(filename, sizeof(filename));
    
    if(file.isDirectory()){
      Serial.print("  DIR : ");
      Serial.println(filename);
      if(levels){
        listDir(fs, filename, levels -1);
      }
    } else {
      Serial.print("  FILE: ");
      Serial.print(filename);
      Serial.print("  SIZE: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}

void createDir(SdFs &fs, const char * path){
  if(fs.mkdir(path)){
    Serial.println("Dir created");
  }
}

void removeDir(SdFs &fs, const char * path){
  if(fs.rmdir(path)){
    Serial.println("Dir removed");
  }
}

void readFile(SdFs &fs, const char * path){
  FsFile file = fs.open(path, O_READ);
  if(!file){
    return;
  }
  while(file.available()){
    Serial.write(file.read());
  }
  file.close();
}

void writeFile(SdFs &fs, const char * path, const char * message){
  FsFile file = fs.open(path, O_WRITE | O_CREAT | O_TRUNC);
  if(!file){
    return;
  }
  file.print(message);
  file.close();
}

void appendFile(SdFs &fs, const char * path, const char * message){
  FsFile file = fs.open(path, O_WRITE | O_CREAT | O_APPEND);
  if(!file){
    return;
  }
  file.print(message);
  file.close();
}

void renameFile(SdFs &fs, const char * path1, const char * path2){
  fs.rename(path1, path2);
}

void deleteFile(SdFs &fs, const char * path){
  fs.remove(path);
}