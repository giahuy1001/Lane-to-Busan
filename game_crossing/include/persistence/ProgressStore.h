#pragma once
#include <string>

class ProgressStore
{
public:
    ProgressStore();

    int  highestUnlockedLevel() const;      
    void setHighestUnlockedLevel(int lvl);  

    void load();
    void save() const;

private:
    int  level_ = 1;
    static std::string filePath();
};
