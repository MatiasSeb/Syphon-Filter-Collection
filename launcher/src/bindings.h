// Asignaciones repetidas en Controles: dos acciones con la misma tecla o el mismo botón
// del mando. La tabla y el esquema de teclado las marcan en amarillo.
#pragma once

#include <string>
#include <vector>

// Para cada acción, el índice de la primera otra acción con la misma asignación, o -1.
// Las teclas se comparan sin mayúsculas ("left shift" == "Left Shift", como keybinds.ini).
// "None" y vacío son "sin asignar" y nunca chocan.
std::vector<int> binding_conflicts(const std::vector<std::string>& binds);

// Misma comparación que binding_conflicts (sin mayúsculas).
bool same_binding(const std::string& a, const std::string& b);
