#include <iostream>
#include <string>
#include <vector>
#include "agencia.h"

using namespace std;

int main()
{
    SistemaAgenciaAstronauta agencia;
    string comando;

    cout << "\n========== AGENCIA ESPACIAL ==========" << endl;

    while (cin >> comando) {
        if (comando == "FIM") {
            cout << "Encerrando sistema..." << endl;
            break;
        }
        else if (comando == "CADASTRAR_ASTRONAUTA") {
            string cpf, nome;
            int idade;

            cin >> cpf >> idade;
            getline(cin >> ws, nome);
            agencia.cadastrarAstronauta(cpf, idade, nome);
        }
        else if (comando == "CADASTRAR_VOO") {
            int codigo;

            cin >> codigo;
            agencia.cadastrarVoo(codigo);
        }
        else if (comando == "ADICIONAR_ASTRONAUTA") {
            string cpf;
            int codigo;

            cin >> cpf;
            cin >> codigo;
            agencia.adicionarAstronautaVoo(cpf, codigo);
        }
        else if (comando == "REMOVER_ASTRONAUTA") {
            string cpf;
            int codigo;

            cin >> cpf;
            cin >> codigo;
            agencia.removerAstronautaVoo(cpf, codigo);
        }
        else if (comando == "LANCAR_VOO") {
            int codigo;

            cin >> codigo;
            agencia.lancarVoo(codigo);
        }
        else if (comando == "EXPLODIR_VOO") {
            int codigo;

            cin >> codigo;
            agencia.explodirVoo(codigo);
        }
        else if (comando == "FINALIZAR_VOO") {
            int codigo;

            cin >> codigo;
            agencia.finalizarVoo(codigo);
        }
        else if (comando == "LISTAR_VOOS") {
            agencia.listarVoos();
        }
        else if (comando == "LISTAR_MORTOS") {
            agencia.listarMortos();
        }
    }

    return 0;
}
