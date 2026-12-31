/*
    Functions to read a file or a file embedded in the executable using RCC by QT
*/

#pragma once

#include <QString>

std::string readFile(const std::string& filename);
std::string readQFile(const QString& path);
