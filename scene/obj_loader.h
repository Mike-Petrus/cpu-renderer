#pragma once

#include "scene/mesh.h"
#include <optional>
#include <string>

std::optional<Mesh> LoadMesh(const std::string& filepath);