#include "registry_manager.h"
#include <fstream>
#include <iostream>

RegistryManager::RegistryManager() {}

RegistryManager::~RegistryManager() {}

HKEY RegistryManager::getBaseKey(const std::string& link, std::string& subKey) {
    size_t pos = link.find('\\');
    if (pos == std::string::npos) {
        subKey = "";
        return NULL;
    }
    
    std::string baseKeyStr = link.substr(0, pos);
    subKey = link.substr(pos + 1);
    
    if (baseKeyStr == "HKEY_CLASSES_ROOT") return HKEY_CLASSES_ROOT;
    if (baseKeyStr == "HKEY_CURRENT_USER") return HKEY_CURRENT_USER;
    if (baseKeyStr == "HKEY_LOCAL_MACHINE") return HKEY_LOCAL_MACHINE;
    if (baseKeyStr == "HKEY_USERS") return HKEY_USERS;
    if (baseKeyStr == "HKEY_CURRENT_CONFIG") return HKEY_CURRENT_CONFIG;
    
    return NULL;
}

std::string RegistryManager::getValue(HKEY baseKey, const std::string& subKey, const std::string& valueName) {
    HKEY hKey;
    if (RegOpenKeyExA(baseKey, subKey.c_str(), 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return "Lỗi";
    }
    
    DWORD dataType;
    DWORD dataSize = 0;
    
    if (RegQueryValueExA(hKey, valueName.c_str(), NULL, &dataType, NULL, &dataSize) != ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return "Lỗi";
    }
    
    std::string result;
    
    if (dataType == REG_SZ || dataType == REG_EXPAND_SZ) {
        char* buffer = new char[dataSize];
        if (RegQueryValueExA(hKey, valueName.c_str(), NULL, NULL, (LPBYTE)buffer, &dataSize) == ERROR_SUCCESS) {
            result = buffer;
        }
        delete[] buffer;
    } else if (dataType == REG_DWORD) {
        DWORD value;
        RegQueryValueExA(hKey, valueName.c_str(), NULL, NULL, (LPBYTE)&value, &dataSize);
        result = std::to_string(value);
    } else {
        result = "Unsupported type";
    }
    
    RegCloseKey(hKey);
    return result.empty() ? "Lỗi" : result;
}

std::string RegistryManager::setValue(HKEY baseKey, const std::string& subKey, const std::string& valueName,
                                      const std::string& value, const std::string& typeValue) {
    HKEY hKey;
    if (RegOpenKeyExA(baseKey, subKey.c_str(), 0, KEY_WRITE, &hKey) != ERROR_SUCCESS) {
        return "Lỗi";
    }
    
    DWORD type;
    if (typeValue == "String") type = REG_SZ;
    else if (typeValue == "DWORD") type = REG_DWORD;
    else if (typeValue == "Binary") type = REG_BINARY;
    else if (typeValue == "Multi-String") type = REG_MULTI_SZ;
    else if (typeValue == "Expandable String") type = REG_EXPAND_SZ;
    else {
        RegCloseKey(hKey);
        return "Lỗi";
    }
    
    LONG result;
    if (type == REG_DWORD) {
        DWORD dwValue = std::stoul(value);
        result = RegSetValueExA(hKey, valueName.c_str(), 0, type, (LPBYTE)&dwValue, sizeof(DWORD));
    } else {
        result = RegSetValueExA(hKey, valueName.c_str(), 0, type, (LPBYTE)value.c_str(), value.length() + 1);
    }
    
    RegCloseKey(hKey);
    return (result == ERROR_SUCCESS) ? "Set value thành công" : "Lỗi";
}

std::string RegistryManager::deleteValue(HKEY baseKey, const std::string& subKey, const std::string& valueName) {
    HKEY hKey;
    if (RegOpenKeyExA(baseKey, subKey.c_str(), 0, KEY_WRITE, &hKey) != ERROR_SUCCESS) {
        return "Lỗi";
    }
    
    LONG result = RegDeleteValueA(hKey, valueName.c_str());
    RegCloseKey(hKey);
    
    return (result == ERROR_SUCCESS) ? "Xóa value thành công" : "Lỗi";
}

std::string RegistryManager::createKey(HKEY baseKey, const std::string& subKey) {
    HKEY hKey;
    DWORD disposition;
    
    LONG result = RegCreateKeyExA(baseKey, subKey.c_str(), 0, NULL, REG_OPTION_NON_VOLATILE,
                                   KEY_WRITE, NULL, &hKey, &disposition);
    
    if (result == ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return "Tạo key thành công";
    }
    
    return "Lỗi";
}

std::string RegistryManager::deleteKey(HKEY baseKey, const std::string& subKey) {
    LONG result = RegDeleteKeyA(baseKey, subKey.c_str());
    return (result == ERROR_SUCCESS) ? "Xóa key thành công" : "Lỗi";
}

std::string RegistryManager::handleRegistryOperation(
    const std::string& option,
    const std::string& link,
    const std::string& valueName,
    const std::string& value,
    const std::string& typeValue) {
    
    std::string subKey;
    HKEY baseKey = getBaseKey(link, subKey);
    
    if (baseKey == NULL) {
        return "Lỗi";
    }
    
    if (option == "Create key") {
        return createKey(baseKey, subKey);
    } else if (option == "Delete key") {
        return deleteKey(baseKey, subKey);
    } else if (option == "Get value") {
        return getValue(baseKey, subKey, valueName);
    } else if (option == "Set value") {
        return setValue(baseKey, subKey, valueName, value, typeValue);
    } else if (option == "Delete value") {
        return deleteValue(baseKey, subKey, valueName);
    }
    
    return "Lỗi";
}

std::string RegistryManager::importRegistry(const std::string& regContent) {
    // Save to temp file
    std::string tempFile = "fileReg.reg";
    std::ofstream file(tempFile);
    if (!file.is_open()) {
        return "Sửa thất bại";
    }
    
    file << regContent;
    file.close();
    
    // Import using regedit
    std::string command = "regedit.exe /s \"" + tempFile + "\"";
    int result = system(command.c_str());
    
    return (result == 0) ? "Sửa thành công" : "Sửa thất bại";
}
