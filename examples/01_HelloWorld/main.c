/* 4DMINE | MIT example */
#include <MineUI.h>
#include <stdio.h>
int main(void) {
    uint32_t n = MineThemeCountV1();
    if (!n) return 1;
    for (uint32_t i = 0; i < n; ++i) {
        MineThemeV1 t;
        if (!MineGetThemeV1(i, &t)) return 2;
        printf("%u  %-20ls  #%06X\n", i, t.name, t.accent);
    }
    return 0;
}
