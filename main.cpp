#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "trie_autocomplete.h"

// Permite usar o sufixo _s se precisar em outro lugar
using namespace Qt::StringLiterals;

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    TrieAutocomplete trieBackend;
    trieBackend.insertWord("banana");
    trieBackend.insertWord("abacaxi");

    engine.rootContext()->setContextProperty("myTrie", &trieBackend);

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);

    // O primeiro argumento é o URI do CMake, o segundo é o nome do arquivo (sem .qml)
    engine.loadFromModule("trabalhoFinal", "Main");

    return app.exec();
}
