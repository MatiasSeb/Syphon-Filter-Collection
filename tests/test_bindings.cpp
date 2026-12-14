// Controles: marcar teclas y botones del mando asignados a más de una acción.
#include "bindings.h"

#include <cstdio>

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

int main() {
    // Sin repetidos: todo -1.
    {
        const auto c = binding_conflicts({"W", "S", "Space", "None", "None"});
        for (int v : c) CHECK(v == -1);   // dos "None" no chocan
    }
    // Teclado: sin distinguir mayúsculas.
    {
        const auto c = binding_conflicts({"Left Shift", "Q", "left shift"});
        CHECK(c[0] == 2);
        CHECK(c[1] == -1);
        CHECK(c[2] == 0);
    }
    // Mando: "" es sin asignar; "a" repetido en tres acciones.
    {
        const auto c = binding_conflicts({"a", "", "b", "a", "", "a"});
        CHECK(c[0] == 3);
        CHECK(c[1] == -1);
        CHECK(c[2] == -1);
        CHECK(c[3] == 0);
        CHECK(c[4] == -1);
        CHECK(c[5] == 0);
    }
    // Ejes con dirección: leftx+ y leftx- son distintos.
    {
        const auto c = binding_conflicts({"leftx+", "leftx-", "lefttrigger"});
        for (int v : c) CHECK(v == -1);
    }
    CHECK(same_binding("Return", "return"));
    CHECK(!same_binding("Return", "Ret"));
    if (failures) return 1;
    std::puts("test_bindings OK");
    return 0;
}
