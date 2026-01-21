#ifndef TRIE_AUTOCOMPLETE_H
#define TRIE_AUTOCOMPLETE_H

#define ALPHABET_SIZE 256

#include <QObject>
#include <QStringList>
#include <string>
#include <vector>
#include <QVariantlist.h>

struct Trie {
    struct Trie *children[ALPHABET_SIZE];
    std::vector<long long> id;
    char info;
    bool isWord;
};

class TrieAutocomplete : public QObject
{
    Q_OBJECT // Necessary for QML communication

public:
    explicit TrieAutocomplete(QObject *parent = nullptr);
    ~TrieAutocomplete();

    void insertWord(const QString word, long long id);
    // The function QML will call
    Q_INVOKABLE QVariantList prefixSearch(const QString &prefix);

private:
    Trie* root;

    // Internal helper functions
    //void insertWord(Trie* root, const char* word);
    void dfsCollectWords(Trie *root, std::string& currentWord, QVariantList& wordsList);
    Trie* createNode(const char info);
    int createIndex(unsigned char letter);
    void freeTrie(Trie* root);
};

#endif // TRIE_AUTOCOMPLETE_H
