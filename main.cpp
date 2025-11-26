#include <iostream>
#include <fstream>
#include <random>      // Pour la generation de nombres aleatoires
#include <string>
#include <numeric>     // Pour std::iota
#include <algorithm>
#include <vector>
#include <chrono>

using namespace std;

enum Color { RED, BLACK };

//Declaration de la classe pour faire friend
template <typename T> class RedBlackTree;

template <typename T> class Node {
    //pour permettre acces aux membres privés
    friend class RedBlackTree<T>;

private:
    T key;
    Color color;
    Node<T>* parent;
    Node<T>* left;
    Node<T>* right;

    // Constructor provided in the prompt
    Node(T k, Color c = RED) : key(k), color(c), parent(nullptr), left(nullptr), right(nullptr) {}
};

template <typename T> class RedBlackTree{
private:
    Node<T>* racine;
public:
    RedBlackTree():racine(nullptr){}
    Color getColor(Node<T>* node) {
        if (node == nullptr) return BLACK;
        return node->color;
    }
    void setColor(Node<T>* node, Color color) {
        if (node == nullptr) return;
        node->color = color;
    }
    Node<T>* minimum(Node<T>* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // remplace le sous-arbre raciné à u par le sous-arbre raciné à v
    void transplant(Node<T>* u, Node<T>* v) {
        if (u->parent == nullptr) {
            racine = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        if (v != nullptr) {
            v->parent = u->parent;
        }
    }
    void leftRotate(Node<T>* x) {
        Node<T>* y = x->right;
        x->right = y->left;
        if (y->left != nullptr) {
            y->left->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == nullptr) {
            racine = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    void rightRotate(Node<T>* y) {
        Node<T>* x = y->left;
        y->left = x->right;
        if (x->right != nullptr) {
            x->right->parent = y;
        }
        x->parent = y->parent;
        if (y->parent == nullptr) {
            racine = x;
        } else if (y == y->parent->left) {
            y->parent->left = x;
        } else {
            y->parent->right = x;
        }
        x->right = y;
        y->parent = x;
    }

    //called to restore the red-black properties
    void insert_fixup(Node<T>* z){
        while(z->parent!= nullptr && getColor(z->parent) == RED){
            if(z->parent==z->parent->parent->left){ //si parent de z est left child
                Node<T>* y = z->parent->parent->right; // z's uncle
                if(getColor(y)==RED){ // cas1: z's parent and uncle are red
                   setColor( z->parent,BLACK);
                   setColor(y,BLACK);
                   setColor(z->parent->parent,RED);
                   z=z->parent->parent;
                }else{
                    if(z==z->parent->right){ // cas2: Uncle is BLACK and z is right child
                        z=z->parent;
                        leftRotate(z);
                    }
                    // cas3: Uncle is BLACK z is left child
                    setColor(z->parent,BLACK);
                    setColor(z->parent->parent,RED);
                    rightRotate(z->parent->parent);
                }
            }else{ //si parent de z est right child
                Node<T>* y = z->parent->parent->left; //uncle
                if(getColor(y)==RED){ // cas1
                   setColor( z->parent,BLACK);
                   setColor(y,BLACK);
                   setColor(z->parent->parent,RED);
                   z=z->parent->parent;
                }else{
                    if (z == z->parent->left) { // cas 2
                        z = z->parent;
                        rightRotate(z);
                    }
                    // cas3
                    setColor(z->parent,BLACK);
                    setColor(z->parent->parent,RED);
                    leftRotate(z->parent->parent);
                }
            }
        }
        setColor(racine,BLACK);
    }

    //insert node z into the tree as if it were an binary search tree, and then it colors z red
    void rd_insert(T key){
        Node<T>* z=new Node<T>(key); //RED by default
        Node<T>* y=nullptr;
        Node<T>* x=racine;
        while(x!= nullptr){  // descend until reaching the sentinel
            y=x;
            if(z->key<x->key){
                x=x->left;
            }else{
                x=x->right;
            }
        }
        z->parent = y; // found the location—insert z with parent y
        if (y == nullptr) {
            racine = z; //tree empty
        } else if (z->key < y->key) {
            y->left = z;
        } else {
            y->right = z;
        }

        if (z->parent == nullptr) {
            z->color = BLACK;
            return;
        }
        if (z->parent->parent == nullptr) {
            return;
        }
        insert_fixup(z);// correct any violations of red-black properties
    }

    // Rééquilibrage après suppression
    // x est le noeud qui remplace le noeud supprimé (ou null)
    // xParent est nécessaire si x est null pour remonter l'arbre
    void delete_fixup(Node<T>* x, Node<T>* xParent) {
        while (x != racine && getColor(x) == BLACK) {
            // Si x est l'enfant gauche
            if (x == (xParent ? xParent->left : nullptr)) {
                Node<T>* w = xParent->right; // Frère de x

                // Cas 1 : Frère rouge
                if (getColor(w) == RED) {
                    setColor(w, BLACK);
                    setColor(xParent, RED);
                    leftRotate(xParent);
                    w = xParent->right;
                }

                // Cas 2 : Les enfants du frère sont noirs
                if (getColor(w->left) == BLACK && getColor(w->right) == BLACK) {
                    setColor(w, RED);
                    x = xParent;
                    xParent = x->parent;
                } else {
                    // Cas 3 : Enfant gauche du frère est rouge
                    if (getColor(w->right) == BLACK) {
                        setColor(w->left, BLACK);
                        setColor(w, RED);
                        rightRotate(w);
                        w = xParent->right;
                    }
                    // Cas 4 : Enfant droit du frère est rouge
                    setColor(w, getColor(xParent));
                    setColor(xParent, BLACK);
                    setColor(w->right, BLACK);
                    leftRotate(xParent);
                    x = racine; // Terminé
                }
            }
            // Miroir : Si x est l'enfant droit
            else {
                Node<T>* w = xParent->left;

                if (getColor(w) == RED) { // Cas 1
                    setColor(w, BLACK);
                    setColor(xParent, RED);
                    rightRotate(xParent);
                    w = xParent->left;
                }

                if (getColor(w->right) == BLACK && getColor(w->left) == BLACK) { // Cas 2
                    setColor(w, RED);
                    x = xParent;
                    xParent = x->parent;
                } else {
                    if (getColor(w->left) == BLACK) { // Cas 3
                        setColor(w->right, BLACK);
                        setColor(w, RED);
                        leftRotate(w);
                        w = xParent->left;
                    }
                    // Cas 4
                    setColor(w, getColor(xParent));
                    setColor(xParent, BLACK);
                    setColor(w->left, BLACK);
                    rightRotate(xParent);
                    x = racine;
                }
            }
        }
        setColor(x, BLACK);
    }

    // Suppression interne
    void rb_delete(Node<T>* z) {
        Node<T>* y = z;
        Node<T>* x;
        Node<T>* xParent; // si x est nullptr
        Color y_original_color = y->color;

        if (z->left == nullptr) {
            x = z->right;
            xParent = z->parent; // sauvegarde du parent pour le fixup
            transplant(z, z->right);
        } else if (z->right == nullptr) {
            x = z->left;
            xParent = z->parent;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            y_original_color = y->color;
            x = y->right;

            if (y->parent == z) {
                xParent = y; // Si y est enfant direct, le parent de x sera y
            } else {
                xParent = y->parent;
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }

        delete z;

        if (y_original_color == BLACK) {
            delete_fixup(x, xParent);
        }
    }

    void rb_remove(T key) {
        Node<T>* nodeToDelete = rb_search(key);
        if (nodeToDelete != nullptr) {
            rb_delete(nodeToDelete);
            cout << "Valeur " << key << " supprimee." << endl;
        } else {
            cout << "Valeur " << key << " non trouvee." << endl;
        }
    }

    Node<T>* rb_search(T key) {
        Node<T>* current = racine;
        while (current != nullptr) {
            if (key == current->key) {
                return current;
            } else if (key < current->key) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        return nullptr;
    }

    void inorderHelper(Node<T>* node) {
        if (node == nullptr) return;
        inorderHelper(node->left);
        cout << node->key << " (" << (node->color == RED ? "RED" : "BLACK") << ") ";
        inorderHelper(node->right);
    }

    void printInOrder() {
        if (racine == nullptr) {
            cout << "Arbre vide." << endl;
        } else {
            inorderHelper(racine);
            cout << endl;
        }
    }

    void lirefichier(string filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Erreur: Impossible d'ouvrir le fichier " << filename << endl;
            return;
        }

        T value;
        int count = 0;
        auto start = chrono::high_resolution_clock::now();

        while (file >> value) {
            rd_insert(value);
            count++;
        }
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;

        file.close();
        cout << count << " elements charges depuis " << filename << "." << endl;

        cout << "Temps d'insertion : " << elapsed.count() << " secondes." << endl;
    }

};

void genererFichier(const string& nomFichier, int N) {
    cout << "Generation de " << N << " entiers aleatoires dans '" << nomFichier << "'..." << endl;

    vector<int> v(N);
    iota(v.begin(), v.end(), 0);

    // 2. Melanger le vecteur
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    shuffle(v.begin(), v.end(), default_random_engine(seed));

    // 3. Écrire le vecteur melange dans le fichier
    ofstream fichier(nomFichier);
    if (!fichier) {
        cerr << "Erreur : Impossible de creer le fichier de donnees." << endl;
        return;
    }

    for (int i = 0; i < N; ++i) {
        fichier << v[i] << "\n";
    }

    fichier.close();
    cout << "Fichier de donnees genere." << endl;
}

int main() {
    const int N = 1000;
    const string NOM_FICHIER = "donnees_mille.txt";
    genererFichier(NOM_FICHIER, N);
    RedBlackTree<int> rbTree;

    cout << "--- Insertion ---" << endl;
    rbTree.rd_insert(20);
    rbTree.rd_insert(10);
    rbTree.rd_insert(30);
    rbTree.rd_insert(5);
    rbTree.printInOrder();

    cout << "\n--- Recherche ---" << endl;
    int valToSearch = 10;
    if (rbTree.rb_search(valToSearch))
        cout << valToSearch << " trouve dans l'arbre." << endl;
    else
        cout << valToSearch << " non trouve." << endl;

    cout << "\n---Suppression (Suppression de 10) ---" << endl;
    rbTree.rb_remove(10);
    rbTree.printInOrder();

    cout << "\nLecture Fichier ---" << endl;

    rbTree.lirefichier(NOM_FICHIER);
    cout << "Arbre apres chargement du fichier :" << endl;
    rbTree.printInOrder();

    return 0;
}
