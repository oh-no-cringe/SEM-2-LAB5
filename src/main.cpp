#include "app/app.h"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc == 2 && string(argv[1]) == "--demo") {
        RunDemo();
        return 0;
    }
    if (argc != 1) {
        cerr << "Запуск: ./build/lr5 или ./build/lr5 --demo" << endl;
        return 1;
    }
    return RunApp();
}
