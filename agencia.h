#ifndef AGENCIA_H_INCLUDED
#define AGENCIA_H_INCLUDED

#include <string>
#include <vector>

class Astronauta {
public:
    std::string cpf;
    std::string nome;
    int idade;
    bool vivo;
    bool disponivel;

    Astronauta(std::string c, int i, std::string n);
};

class Voo {
public:
    int codigo;
    std::vector<std::string> passageirosCPF;
    int estado;

    Voo(int c);
};

class SistemaAgenciaAstronauta {
public:
    std::vector<Astronauta> astronautas;
    std::vector<Voo> voos;

    void cadastrarAstronauta(std::string cpf, int idade, std::string nome);
    void cadastrarVoo(int codigo);
    void adicionarAstronautaVoo(std::string cpf, int codigoVoo);
    void removerAstronautaVoo(std::string cpf, int codigoVoo);
    void lancarVoo(int codigo);
    void explodirVoo(int codigo);
    void finalizarVoo(int codigo);
    void listarVoos();
    void listarMortos();
};

#endif // AGENCIA_H_INCLUDED
