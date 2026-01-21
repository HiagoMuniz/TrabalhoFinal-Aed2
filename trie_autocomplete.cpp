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

    root->id.~vector<long long>();

    free(root);
    return;
}

int TrieAutocomplete::createIndex(unsigned char letter){
    return (int) letter;
}

QVariantList TrieAutocomplete::prefixSearch(const QString &prefix){
    Trie* temp = root;

    std::string stdPrefix = prefix.toStdString();
    int size = stdPrefix.length();

    for (int i = 0; i < size; i ++){
         int index = createIndex( ( unsigned char ) stdPrefix[i]);
        if (temp->children[index] == NULL) {
             return QVariantList();
        }
        temp = temp->children[index];
    }

    std::string wordBuilder = stdPrefix;
    QVariantList wordsIdList;
    dfsCollectWords(temp, wordBuilder, wordsIdList);
    return wordsIdList;
}

void TrieAutocomplete::dfsCollectWords(Trie* root, std::string& currentWord, QVariantList& wordsIdList){

    if (root == NULL) return;

    if ( root->isWord ){
        QVariantMap entry;

        entry["text"] = QString::fromStdString(currentWord);

        if (!root->id.empty()) {
            entry["id"] = (double)root->id.back();
        } else {
            entry["id"] = -1.0;
        }

        wordsIdList.append(entry);    }

    for ( int i = 0; i < ALPHABET_SIZE; i++ ){
        if (root->children[i]){
            currentWord.push_back(root->children[i]->info);
            dfsCollectWords(root->children[i], currentWord, wordsIdList);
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
        new (&node->id) std::vector<long long>();
    }
    return node;
}

void TrieAutocomplete::insertWord(const QString Qword, long long id){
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
    temp->id.push_back(id);
    return;
}
