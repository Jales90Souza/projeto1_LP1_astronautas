#include "agencia.h"
#include <iostream>

using namespace std;

// Construtores
Astronauta::Astronauta(string c, int i, string n) {
    cpf = c;
    idade = i;
    nome = n;
    vivo = true;
    disponivel = true;
}

Voo::Voo(int c) {
    codigo = c;
    estado = 0; // Comeca como planejado
}

// Implementacao dos métodos do Sistema
// 1 - Metodo para cadastrar Astronauta
void SistemaAgenciaAstronauta::cadastrarAstronauta(string cpf, int idade, string nome) {
    for (int i = 0; i < astronautas.size(); i++) {
        if (astronautas[i].cpf == cpf) {
            cout << "Erro: CPF ja cadastrado." << endl;
            return;
        }
    }
    Astronauta novo(cpf, idade, nome);
    astronautas.push_back(novo);
    cout << "Astronauta " << nome << " cadastrado com sucesso!" << endl;
}

// 2 - Metodo para cadastrar Voo
void SistemaAgenciaAstronauta::cadastrarVoo(int codigo) {
    for (int i = 0; i < voos.size(); i++) {
        if (voos[i].codigo == codigo) {
            cout << "Erro: Codigo de voo ja existe." << endl;
            return;
        }
    }
    voos.push_back(Voo(codigo));
    cout << "Voo " << codigo << " cadastrado com sucesso!" << endl;
}

// 3 - Metodo para adicionar Astronauta em Voo
void SistemaAgenciaAstronauta::adicionarAstronautaVoo(string cpf, int codigoVoo) {
    int indiceVoo = -1;
    for (int i = 0; i < voos.size(); i++) {
        if (voos[i].codigo == codigoVoo) {
            indiceVoo = i;
        }
    }
    if (indiceVoo == -1 || voos[indiceVoo].estado != 0) {
        cout << "Erro: Voo nao encontrado ou nao esta planejado." << endl;
        return;
    }
    for (int i = 0; i < astronautas.size(); i++) {
        if (astronautas[i].cpf == cpf) {
            if (!astronautas[i].vivo) {
                cout << "Erro: Astronauta morto." << endl;
                return;
            }
            for(int j=0; j < voos[indiceVoo].passageirosCPF.size(); j++) {
                if(voos[indiceVoo].passageirosCPF[j] == cpf) {
                    cout << "Erro: Astronauta ja esta neste voo." << endl;
                    return;
                }
            }
            voos[indiceVoo].passageirosCPF.push_back(cpf);
            cout << "Astronauta adicionado ao voo!" << endl;
            return;
        }
    }
    cout << "Erro: Astronauta nao encontrado." << endl;
}

// 4 - Metodo para remover Astronauta de Voo
void SistemaAgenciaAstronauta::removerAstronautaVoo(string cpf, int codigoVoo) {
    for (int i = 0; i < voos.size(); i++) {
        if (voos[i].codigo == codigoVoo && voos[i].estado == 0) {
            for (int j = 0; j < voos[i].passageirosCPF.size(); j++) {
                if (voos[i].passageirosCPF[j] == cpf) {
                    voos[i].passageirosCPF.erase(voos[i].passageirosCPF.begin() + j);
                    cout << "Astronauta removido do voo." << endl;
                    return;
                }
            }
        }
    }
    cout << "Erro: Nao foi possivel remover (Voo ja lancado ou CPF nao esta no voo)." << endl;
}

// 5 - Metodo para lancar Voo
void SistemaAgenciaAstronauta::lancarVoo(int codigo) {
    for (int i = 0; i < voos.size(); i++) {
        if (voos[i].codigo == codigo && voos[i].estado == 0) {
            if (voos[i].passageirosCPF.size() == 0) {
                cout << "Erro: Voo sem passageiros." << endl;
                return;
            }
            // Verificar se todos estao vivos e disponiveis
            for (int j = 0; j < voos[i].passageirosCPF.size(); j++) {
                for (int k = 0; k < astronautas.size(); k++) {
                    if (astronautas[k].cpf == voos[i].passageirosCPF[j]) {
                        if (!astronautas[k].vivo || !astronautas[k].disponivel) {
                            cout << "Erro: Astronauta " << astronautas[k].nome << " indisponivel ou morto." << endl;
                            return;
                        }
                    }
                }
            }

            voos[i].estado = 1;
            for (int j = 0; j < voos[i].passageirosCPF.size(); j++) {
                for (int k = 0; k < astronautas.size(); k++) {
                    if (astronautas[k].cpf == voos[i].passageirosCPF[j]) {
                        astronautas[k].disponivel = false;
                    }
                }
            }
            cout << "Voo lancado com sucesso!" << endl;
            return;
        }
    }
    cout << "Erro: Voo nao encontrado ou ja lancado." << endl;
}

// 6 - Metodo para explodir Voo
void SistemaAgenciaAstronauta::explodirVoo(int codigo) {
    for (int i = 0; i < voos.size(); i++) {
        if (voos[i].codigo == codigo && voos[i].estado == 1) {
            voos[i].estado = 3;
            for (int j = 0; j < voos[i].passageirosCPF.size(); j++) {
                for (int k = 0; k < astronautas.size(); k++) {
                    if (astronautas[k].cpf == voos[i].passageirosCPF[j]) {
                        astronautas[k].vivo = false;
                        astronautas[k].disponivel = false;
                    }
                }
            }
            cout << "Voo finalizado com explosao. Lamentamos as perdas." << endl;
            return;
        }
    }
    cout << "Erro: Voo nao esta em curso." << endl;
}

// 7 - Metodo para finalizar Voo com sucesso
void SistemaAgenciaAstronauta::finalizarVoo(int codigo) {
    for (int i = 0; i < voos.size(); i++) {
        if (voos[i].codigo == codigo && voos[i].estado == 1) {
            voos[i].estado = 2;
            for (int j = 0; j < voos[i].passageirosCPF.size(); j++) {
                for (int k = 0; k < astronautas.size(); k++) {
                    if (astronautas[k].cpf == voos[i].passageirosCPF[j]) {
                        astronautas[k].disponivel = true;
                    }
                }
            }
            cout << "Voo finalizado com sucesso!" << endl;
            return;
        }
    }
    cout << "Erro: Voo nao esta em curso." << endl;
}

// 8 - Metodo para listar Voos
void SistemaAgenciaAstronauta::listarVoos() {
    string TiposDeVoos[] = {"PLANEJADOS", "EM CURSO", "SUCESSO", "EXPLODIDOS"};
    for (int k = 0; k < 4; k++) {
        cout << "\n--- VOOS " << TiposDeVoos[k] << " ---" << endl;
        for (int i = 0; i < voos.size(); i++) {
            if (voos[i].estado == k) {
                cout << "Codigo: " << voos[i].codigo << " | Passageiros: ";
                for (int j = 0; j < voos[i].passageirosCPF.size(); j++) {
                    cout << voos[i].passageirosCPF[j] << " ";
                }
                cout << endl;
            }
        }
    }
}

// 9 - Metodo para listar Mortos
void SistemaAgenciaAstronauta::listarMortos() {
    cout << "\n--- ASTRONAUTAS MORTOS ---" << endl;
    for (int i = 0; i < astronautas.size(); i++) {
        if (!astronautas[i].vivo) {
            cout << "CPF: " << astronautas[i].cpf << " - Nome: " << astronautas[i].nome << endl;
            cout << "Voos que participou: ";
            for (int j = 0; j < voos.size(); j++) {
                if (voos[j].estado >= 1) {
                    for (int k = 0; k < voos[j].passageirosCPF.size(); k++) {
                        if (voos[j].passageirosCPF[k] == astronautas[i].cpf) {
                            cout << voos[j].codigo << " ";
                        }
                    }
                }
            }
            cout << endl;
        }
    }
}
