#include <cstring>
#include <trie_autocomplete.h>

#define ALPHABET_SIZE 256

TrieAutocomplete::TrieAutocomplete(QObject *parent)
    : QObject(parent)
{
    root = createNode('\0');
}

// 2. Destructor: Clean up memory
TrieAutocomplete::~TrieAutocomplete()
{
    freeTrie(root);
}

void TrieAutocomplete::freeTrie(Trie* root){
    if (root == NULL) return;

    for ( int i = 0; i < ALPHABET_SIZE; i++){
        if ( root->children[i] ){
             freeTrie(root->children[i]);
        }
    }

    free(root);
    return;
}

int TrieAutocomplete::createIndex(unsigned char letter){
    return (int) letter;
}

QStringList TrieAutocomplete::prefixSearch(const QString &prefix){
    Trie* temp = root;

    std::string stdPrefix = prefix.toStdString();
    int size = stdPrefix.length();

    for (int i = 0; i < size; i ++){
         int index = createIndex( ( unsigned char ) stdPrefix[i]);
        if (temp->children[index] == NULL) {
             return QStringList();
        }
        temp = temp->children[index];
    }

    std::string wordBuilder = stdPrefix;
    QStringList wordsList;
    dfsCollectWords(temp, wordBuilder, wordsList);
    return wordsList;
}

void TrieAutocomplete::dfsCollectWords(Trie* root, std::string& currentWord, QStringList& wordList){

    if (root == NULL) return;

    if ( root->isWord ){
        wordList.append(QString::fromStdString(currentWord));
    }

    for ( int i = 0; i < ALPHABET_SIZE; i++ ){
        if (root->children[i]){
            currentWord.push_back(root->children[i]->info);
            dfsCollectWords(root->children[i], currentWord, wordList);
            currentWord.pop_back();
        }
    }

    return;
}

Trie* TrieAutocomplete::createNode(const char info){
    Trie* node = (Trie*) calloc(1, sizeof(Trie));
    if ( node ){
     node->info = info;
     node->isWord = false;
    }
    return node;
}

void TrieAutocomplete::insertWord(const QString Qword){
    int size = Qword.length();
    Trie *temp = root;

    for ( int i = 0; i < size; i++ ){
        QChar character = Qword.at(i);

        char letter = character.toLatin1();
        int index = createIndex((unsigned char)letter);

        if (temp->children[index] == nullptr) {
            temp->children[index] = createNode(letter);
        }
        temp = temp->children[index];
    }

    temp->isWord = true;

    return;
}
