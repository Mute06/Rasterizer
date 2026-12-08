
#ifndef SCENE_PARSER_H
#define SCENE_PARSER_H

#include <string>
#include "scene.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

#include "json.hpp"

Scene ParseScene(const std::string& filename);

#endif // SCENE_PARSER_H
