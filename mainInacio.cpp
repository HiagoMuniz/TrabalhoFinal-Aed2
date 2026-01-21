#include <iostream>
#include <fstream>
#include "json.hpp"
#include <stdlib.h>
#include <map>
#include <string.h>
#include <iomanip>
#include "trie_autocomplete.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

using json = nlohmann::json;
using namespace std;

int counter = 0;

typedef struct StreetInfo {

    long long osmid;
    string highway;
    string name;
    bool oneway;

}StreetInfo;

typedef struct CityEdge {

    long long to;
    double len;
    StreetInfo info;
    CityEdge *next;

} CityEdge;

typedef struct CityNode{

    long long id;
    double x;
    double y;
    int street_count;
    CityEdge *Edges;
    int size;

} CityNode;

typedef struct ConversionMaps {

    map< long long, string > IdToLabel;
    map< string, long long > LabelToId;

} ConversionMaps;

CityNode* MakeList( map< long long, int > &IdToIdx , ConversionMaps conversionMaps, TrieAutocomplete& trie );
void CompleteList( CityNode *AdjList, map< long long, int > &IdToIdx );
void AddEdge( CityNode *AdjList, long long from, long long to, double len, StreetInfo infos, map< long long, int > &IdToIdx );
void FreeList( CityNode *AdjList );
ConversionMaps MakeMaps();
string IdToLabel( long long ID, map< long long, string > &IdToLabel );
// Fazer fução LabelToId


int main(int argc, char* argv[]) {

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    //freopen("relatorio.txt", "w", stdout);

    TrieAutocomplete trie;
    map< long long, int > IdToIdx;
    ConversionMaps conversionMaps = MakeMaps();

    CityNode *AdjList = MakeList( IdToIdx, conversionMaps, trie );

    CompleteList( AdjList, IdToIdx );

    //int limit = AdjList[0].size;
    int limit = 10;

    for (int i = 0; i < limit; i++) {

        printf("NO [%d]\n", i);
        cout << "   ID OSM : " << IdToLabel(AdjList[i].id, conversionMaps.IdToLabel) << endl;
        printf(" Numero de Ruas Associadas: %d\n", AdjList[i].street_count );
        printf("   Coords : (%.5f, %.5f)\n", AdjList[i].y, AdjList[i].x);

        // 2. Percorre a lista encadeada de arestas deste nó
        CityEdge *curr = AdjList[i].Edges;

        if (curr == NULL) {
            printf("   --> (Sem conexoes)\n");
        }

        while (curr != NULL) {
            cout<< "   --> [Aresta] Para ID: " << IdToLabel( curr->to, conversionMaps.IdToLabel) << " | Dist: " << fixed << setprecision(2) << curr->len << "m" << endl;

            printf("       |__ Nome: %s\n", curr->info.name.c_str());
            printf("       |__ Tipo: %s\n", curr->info.highway.c_str());
            printf("       |__ Mao Unica: %s\n", curr->info.oneway ? "SIM" : "NAO");
            printf("       |__ OSMID: %lld\n", curr->info.osmid);

            curr = curr->next;
        }
        printf("------------------------------------------------------\n");
    }

    engine.rootContext()->setContextProperty("myTrie", &trie);

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);

    // O primeiro argumento é o URI do CMake, o segundo é o nome do arquivo (sem .qml)
    engine.loadFromModule("trabalhoFinal", "Main");

    FreeList(AdjList);
    return app.exec();

}

CityNode* MakeList( map< long long, int > &IdToIdx, ConversionMaps conversionMaps, TrieAutocomplete &trie ) {

    ifstream file("nodes.json");
    if (!file.is_open() ){
        printf(" Erro ao abrir arquivo nodes.json");
        exit(1);
    }

    json nodes;
    file >> nodes;

    int size = nodes.size();

    CityNode *AdjList = (CityNode*)malloc(sizeof(CityNode) * size );

    AdjList[0].size = size;

    for( int i = 0; i < size; i++ ) {

        json curr = nodes[i];

        AdjList[i].id = curr["id"];
        AdjList[i].x = curr["x"];
        AdjList[i].y = curr["y"];
        AdjList[i].street_count = curr["street_count"];
        AdjList[i].Edges = NULL;

        auto it = conversionMaps.IdToLabel.find(AdjList[i].id);

        if (it != conversionMaps.IdToLabel.end()) {
            // Passamos a string (label) E o ID
            QString labelQt = QString::fromStdString(it->second);
            trie.insertWord(labelQt, AdjList[i].id);        }

        IdToIdx.insert( {AdjList[i].id, i} );
    }

    return AdjList;

}

void AddEdge( CityNode *AdjList, long long from, long long to, double len, StreetInfo infos, map< long long, int > &IdToIdx ) {

    auto it = IdToIdx.find(from);
    int fromIdx = it->second;

    CityEdge *newEdge = new CityEdge;

    newEdge->to = to;
    newEdge->len = len;
    newEdge->info = infos;

    newEdge->next = AdjList[fromIdx].Edges;
    AdjList[fromIdx].Edges = newEdge;


}

void CompleteList( CityNode *AdjList, map< long long, int > &IdToIdx ){

    ifstream file("edges.json");
    if (!file.is_open() ){
        printf(" Erro ao abrir arquivo edges.json");
        exit(1);
    }

    json edges;
    file >> edges;

    int size = edges.size();

    for( int i = 0; i < size; i++ ) {

        json curr = edges[i];

        long long from = curr["u"];
        long long to = curr["v"];
        double len = curr["data"]["length"];

        StreetInfo info;


        // EVENTUALMENTE CRIAR FUNÇÕES MELHORES DE TRATAMENTO PARA CADA TIPO DE DADO

        if ( !curr["data"]["name"].is_array() && !curr["data"]["name"].is_null() ) {
            info.name = curr["data"].value("name", "No Registred Name");
        } else if( !curr["data"]["name"].empty() ) {
            info.name = curr["data"]["name"][0];
        } else {
            info.name = "No Registred Name";
        }

        if ( !curr["data"]["oneway"].is_array() && !curr["data"]["oneway"].is_null() ) {
            info.oneway = curr["data"].value("oneway", false);
        } else if ( !curr["data"]["oneway"].empty() ) {
            info.oneway = curr["data"]["oneway"][0];
        } else {
            info.oneway = false;
        }

        if ( !curr["data"]["highway"].is_array() && !curr["data"]["highway"].is_null() ) {
            info.highway = curr["data"].value("highway", "No Registred Highway");
        } else if( !curr["data"]["highway"].empty() ) {
            info.highway = curr["data"]["highway"][0];
        } else {
            info.highway = "No Registred Highway";
        }

        if ( !curr["data"]["osmid"].is_array() && !curr["data"]["osmid"].is_null() ) {
            info.osmid = curr["data"].value("osmid", 0);
        } else {
            info.osmid = curr["data"]["osmid"][0];
        }

        AddEdge( AdjList, from, to, len, info, IdToIdx );


    }
}

ConversionMaps MakeMaps(){

    ConversionMaps map;

    ifstream file("nodes_to_label.json");
    if (!file.is_open() ){
        printf(" Erro ao abrir arquivo nodes_to_label.json");
        exit(1);
    }

    json nodetolabel;
    file >> nodetolabel;

    for ( auto& item : nodetolabel.items() ) {

        string label = item.value();
        long long id = std::stoll(item.key());

        map.IdToLabel.insert( {id, label} );
        map.LabelToId.insert( {label, id} );
    }

    return map;

}

string IdToLabel( long long ID, map< long long, string > &IdToLabel ) {

    auto it = IdToLabel.find(ID);

    if ( it != IdToLabel.end() ) {
        return it->second;
    }

    return "Cruzamento sem Registro";

}
void FreeList( CityNode *AdjList ) {

    CityEdge *currEdge, *temp;

    for ( int i = 0; i < AdjList[0].size; i++ ) {

        currEdge = AdjList[i].Edges;

        while( currEdge != NULL ){

            temp = currEdge;
            currEdge = currEdge->next;
            delete(temp);

        }
    }

    free(AdjList);

}
