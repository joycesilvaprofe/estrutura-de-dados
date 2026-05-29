Para rodar no VS Code, abra o terminal integrado e execute:

g++ -std=c++17 -Wall -o kingdoms kingdoms_online.cpp
./kingdoms          # Linux/macOS
kingdoms.exe        # Windows

O arquivo contém as três estruturas completas e independentes, cada uma com sua classe, destrutor 
(sem memory leak) e bloco de teste no main. Você pode mexer diretamente nos testes do main para 
experimentar casos de borda — por exemplo, tentar dar dequeue numa fila vazia, ou pop numa pilha vazia,
e ver o tratamento de erro.
