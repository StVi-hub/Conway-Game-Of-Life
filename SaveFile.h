//
// Created by steve on 26/11/2024.
//

#ifndef SAVEFILE_H
#define SAVEFILE_H

#include "Grid.h"
#include <string>

class SaveFile {
public:
    static void save(const Grid& grid, const std::string& filename);
    static void load(Grid& grid, const std::string& filename);
    void setCellStates(Grid& grid, const std::vector<std::vector<char>>& tempGrid, int startRow, int endRow, int width) const;
};

#endif // SAVEFILE_H
