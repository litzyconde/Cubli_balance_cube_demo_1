#ifndef SPIFFS_MANAGER_H
#define SPIFFS_MANAGER_H

#include <SPIFFS.h>

class SPIFFSManager {
public:
    static bool begin() {
        return SPIFFS.begin(true);
    }
    
    static bool fileExists(const char* path) {
        return SPIFFS.exists(path);
    }
    
    static String readFile(const char* path) {
        File file = SPIFFS.open(path, "r");
        if (!file) return String();
        String content = file.readString();
        file.close();
        return content;
    }
    
    static bool writeFile(const char* path, const String& content) {
        File file = SPIFFS.open(path, "w");
        if (!file) return false;
        size_t bytesWritten = file.print(content);
        file.close();
        return bytesWritten > 0;
    }
    
    static bool appendFile(const char* path, const String& content) {
        File file = SPIFFS.open(path, FILE_APPEND);
        if (!file) return false;
        size_t bytesWritten = file.print(content);
        file.close();
        return bytesWritten > 0;
    }
    
    static bool deleteFile(const char* path) {
        return SPIFFS.remove(path);
    }
    
    static size_t getFileSize(const char* path) {
        File file = SPIFFS.open(path, "r");
        if (!file) return 0;
        size_t size = file.size();
        file.close();
        return size;
    }
};

#endif
