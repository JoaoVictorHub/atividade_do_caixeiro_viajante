#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

// Lista de Adjacência
using Grafo = map<string, vector<pair<string, int>>>;

// Algoritmo de Dijkstra para encontrar o caminho mais curto
pair<int, vector<string>> dijkstra(const Grafo& grafo, const string& inicio, const string& destino) {
    // Armazena a menor distância conhecida do 'inicio' para cada nó
    map<string, int> distancia;
    // Armazena o predecessor de cada nó no caminho mais curto
    map<string, string> predecessor;

    // Inicializa todas as distâncias como infinito (máximo inteiro)
    for (const auto& par : grafo) {
        distancia[par.first] = numeric_limits<int>::max();
    }
    
    // Distância do nó de início para ele mesmo é zero
    distancia[inicio] = 0;

    // Fila de Prioridade (min-heap)
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;
    pq.push({0, inicio});

    // Processamento dos Nós
    while (!pq.empty()) {
        int d_atual = pq.top().first;
        string u = pq.top().second;
        pq.pop();

        // Se a distância que acabamos de retirar é maior do que a distância já registrada, isso significa que encontramos um caminho mais curto antes.
        // Ignora este caminho obsoleto.
        if (d_atual > distancia[u]) {
            continue;
        }

        // Se chegamos ao destino, podemos parar e reconstruir o caminho
        if (u == destino) {
            break;
        }

        // Explora os vizinhos de 'u'
        for (const auto& aresta : grafo.at(u)) {
            string v = aresta.first;
            int peso = aresta.second;

            // Verifica se um novo caminho para 'v' através de 'u' é mais curto do que o caminho mais curto conhecido até agora.
            if (distancia[u] + peso < distancia[v]) {
                distancia[v] = distancia[u] + peso;
                predecessor[v] = u; // 'u' é o novo predecessor de 'v'
                pq.push({distancia[v], v});
            }
        }
    }

    // Reconstrução do Caminho
    vector<string> caminho;
    int custo_total = distancia[destino];
    
    // Verifica se o destino foi alcançado (se a distância não é infinita)
    if (custo_total == numeric_limits<int>::max()) {
        return {0, {"Caminho não encontrado"}};
    }
    
    string atual = destino;
    while (atual != "") {
        caminho.push_back(atual);
        if (atual == inicio) break;
        atual = predecessor[atual];
    }
    
    // O caminho foi construído do destino para o início, então invertemos.
    reverse(caminho.begin(), caminho.end());
    return {custo_total, caminho};
}

// Função principal
int main() {
    // Definição do Grafo
    Grafo grafo;
    // Dados do grafo (cidades e distâncias)
    grafo["Arad"]          = {{"Zerind", 75}, {"Sibiu", 140}, {"Timisoara", 118}};
    grafo["Zerind"]        = {{"Arad", 75}, {"Oradea", 71}};
    grafo["Oradea"]        = {{"Zerind", 71}, {"Sibiu", 151}};
    grafo["Sibiu"]         = {{"Arad", 140}, {"Oradea", 151}, {"Fagaras", 99}, {"Rimnicu Vilcea", 80}};
    grafo["Timisoara"]     = {{"Arad", 118}, {"Lugoj", 111}};
    grafo["Lugoj"]         = {{"Timisoara", 111}, {"Mehadia", 70}};
    grafo["Mehadia"]       = {{"Lugoj", 70}, {"Drobeta", 75}};
    grafo["Drobeta"]       = {{"Mehadia", 75}, {"Craiova", 120}};
    grafo["Craiova"]       = {{"Drobeta", 120}, {"Rimnicu Vilcea", 146}, {"Pitesti", 138}};
    grafo["Rimnicu Vilcea"]= {{"Sibiu", 80}, {"Pitesti", 97}, {"Craiova", 146}};
    grafo["Fagaras"]       = {{"Sibiu", 99}, {"Bucharest", 211}};
    grafo["Pitesti"]       = {{"Rimnicu Vilcea", 97}, {"Craiova", 138}, {"Bucharest", 101}};
    grafo["Bucharest"]     = {{"Fagaras", 211}, {"Pitesti", 101}, {"Giurgiu", 90}, {"Urziceni", 85}};
    grafo["Giurgiu"]       = {{"Bucharest", 90}};
    grafo["Urziceni"]      = {{"Bucharest", 85}, {"Vaslui", 142}, {"Hirsova", 98}};
    grafo["Hirsova"]       = {{"Urziceni", 98}, {"Eforie", 86}};
    grafo["Eforie"]        = {{"Hirsova", 86}};
    grafo["Vaslui"]        = {{"Urziceni", 142}, {"Iasi", 92}};
    grafo["Iasi"]          = {{"Vaslui", 92}, {"Neamt", 87}};
    grafo["Neamt"]         = {{"Iasi", 87}};
    
    // Execução
    string inicio = "Arad";
    string destino = "Bucharest";

    cout << "Executando Dijkstra de " << inicio << " para " << destino << "..." << endl;
    cout << "------------------------------------------------------\n" << endl;

    auto resultado = dijkstra(grafo, inicio, destino);
    int custo_minimo = resultado.first;
    vector<string> caminho_minimo = resultado.second;

    cout << "Caminho Ideal Encontrado:" << endl;
    
    // Imprime o caminho
    for (size_t i = 0; i < caminho_minimo.size(); ++i) {
        cout << caminho_minimo[i];
        if (i < caminho_minimo.size() - 1) {
            cout << " -> ";
        }
    }
    cout << endl;
    cout << "Distância Total: " << custo_minimo << " km" << endl;
    return 0;
}