#ifndef REGISTRY_MANAGER_H
#define REGISTRY_MANAGER_H

#include <windows.h>
#include <string>

class RegistryManager {
public:
    RegistryManager();
    ~RegistryManager();
    
    std::string handleRegistryOperation(
        const std::string& option,
        const std::string& link,
        const std::string& valueName,
        const std::string& value,
        const std::string& typeValue
    );
    
    std::string importRegistry(const std::string& regContent);
    
private:
    HKEY getBaseKey(const std::string& link, std::string& subKey);
    std::string getValue(HKEY baseKey, const std::string& subKey, const std::string& valueName);
    std::string setValue(HKEY baseKey, const std::string& subKey, const std::string& valueName, 
                        const std::string& value, const std::string& typeValue);
    std::string deleteValue(HKEY baseKey, const std::string& subKey, const std::string& valueName);
    std::string createKey(HKEY baseKey, const std::string& subKey);
    std::string deleteKey(HKEY baseKey, const std::string& subKey);
};

#endif // REGISTRY_MANAGER_H
