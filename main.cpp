#include <iostream>
#include <string>
#include <stdexcept>
#include "lexer.h"
#include "parseur.h"

void tester(const std::string& expr) {
    std::cout << "Expression : " << expr << std::endl;
    Lexer l(expr);
    Parseur p(&l);
    try {
        int result = p.run();
        std::cout << "Resultat   : " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Erreur     : " << e.what() << std::endl;
    }
    std::cout << std::endl;
}

int main() {
    tester("1+34*123");         // 1 + (34*123) = 4183
    tester("(1+34)*123");       // 35 * 123 = 4305
    tester("2+3*4");            // 2 + 12 = 14  (* priority over +)
    tester("2*3+4");            // 6 + 4 = 10
    tester("1+2+3");            // (1+2)+3 = 6  (left-assoc +)
    tester("2*3*4");            // (2*3)*4 = 24 (left-assoc *)
    tester("(2+3)*(4+5)");      // 5 * 9 = 45
    tester("42");               // 42
    tester("(((7)))");          // 7
    tester("1+2*3+4*5");        // 1+6+20 = 27
    return 0;
}
