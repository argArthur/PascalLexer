/* Nome: Arthur Alves Ribeiro Gordo 
 * RA: 241024293 
 *
 * Analisador léxico para pascal
 * SO: Linux (Ubuntu 24)
 * Compilador: g++ 13.3.0
 */
 
#include <iostream>
#include <fstream>
#include <unordered_map>

int simbolo;
char proximo = '\n'; // hacky
int posicao = 0;

int codigo_de_identificador = 45;
int codigo_de_numero = 60;

std::string letras = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
std::string digitos = "0123456789";

std::unordered_map<std::string, int> palavras_reservadas = 
{ {"PROGRAM", 1},
  {"LABEL", 2},
  {"VAR", 3},
  {"PROCEDURE", 4},
  {"FUNCTION", 5},
  {"BEGIN", 6},
  {"END", 7},
  {"IF", 8},
  {"THEN", 9},
  {"ELSE", 10},
  {"WHILE", 11},
  {"DO", 12},
  {"OR", 13},
  {"AND", 14},
  {"DIV", 15},
  {"NOT", 16},
  {"INTEGER", 17} };

std::unordered_map<std::string, int> simbolos_especiais =
{ {".", 18},
  {";", 19},
  {",", 20},
  {"(", 21},
  {")", 22},
  {":", 23},
  {"=", 24},
  {"<", 25},
  {">", 26},
  {"+", 27},
  {"-", 28},
  {"*", 29} };

std::unordered_map<std::string, int> simbolos_especiais_compostos =
{ {":=", 30},
  {"(*", 31},
  {"*)", 32} };

std::string espacoBranco = " \t\n";

int CODIGO(std::string& lexema) {
    auto it = simbolos_especiais_compostos.find(lexema);
    if (it != simbolos_especiais_compostos.end()) return it->second;

    it = simbolos_especiais.find(lexema);
    if (it != simbolos_especiais.end()) return it->second;

    it = palavras_reservadas.find(lexema);
    if (it != palavras_reservadas.end()) return it->second;

    return -1;
}

void PROXIMO(std::ifstream& stream) {
    proximo = stream.get();
    ++posicao;

    // capitalizar
    if (proximo >= 'a' && proximo <= 'z')
        proximo += 'A' - 'a';

    if (proximo == EOF) exit(0);
}

void ERRO() {
    std::cout << "\nhouve um erro na posicao " << posicao << '\n';
}

int lerSimbolo(std::ifstream& inputStream) {
    std::string atomo = "";

    while (espacoBranco.find(proximo) != std::string::npos) {
        if (proximo == '\n' || proximo == '\t')
            std::cout << proximo;

        PROXIMO(inputStream);
    }

    // std::cout << proximo;
    if (simbolos_especiais.count(std::string{proximo})) {
        std::string s = {proximo}; PROXIMO(inputStream);

        if (s.compare(":") == 0 && proximo == '=') {
            s.push_back(proximo); PROXIMO(inputStream);
        }

        simbolo = CODIGO(s);

     } else if (letras.find(proximo) != std::string::npos) {

         do {
             atomo.push_back(proximo); PROXIMO(inputStream);
         } while(letras.find(proximo) != std::string::npos || digitos.find(proximo) != std::string::npos);

         if (palavras_reservadas.count(atomo))
             simbolo = CODIGO(atomo);
         else
             simbolo = codigo_de_identificador;

     } else if (digitos.find(proximo) != std::string::npos) {

         do {
             atomo.push_back(proximo); PROXIMO(inputStream);
         } while(digitos.find(proximo) != std::string::npos);

         if (letras.find(proximo) != std::string::npos) {
             std::cout << "\n\nnumero literal mal-formulado lendo atomo " << atomo << proximo;
             ERRO();
             std::cout << "\n";
         }

         simbolo = codigo_de_numero;
     } else {
         std::cout << "\n\nsimbolo desconhecido com codigo: " << static_cast<int>(proximo);
         ERRO(); PROXIMO(inputStream);
         std::cout << "\n";
     }

    return simbolo;
}

int main() {

    // open test file
    std::ifstream inputStream("exemplo1.txt");

    while (proximo != EOF) {
        // std::cout << proximo;
        std::cout << lerSimbolo(inputStream) << ' ';
    }
}
