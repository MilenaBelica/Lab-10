#include <iostream>
#include <stdio.h>
#include <stdlib.h> // cls do czyszczenia ekranu
using namespace std;

void insertNode(int key, string data);
void displayList();
void deleteNode();
void displayListToChoose();
int deleteElement(int numer);
void deleteElement2(Node* elementToRemove);
void elementToModificate(int ToModificate);



struct Node { //kod 10_01
    int key = -1;
    string data = "";
    Node* next = nullptr;
};

Node* head = nullptr; //globalny wskaznik zawsze pokazujacy pierszy wezel
Node* LastAdded = nullptr; // zawsze wskazuje na koniec tablicy

//zadanie 1
void insertNode(int key, string data) {
    Node* newNode = new Node();
    newNode->key = key;
    newNode->data = data;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode; //jak nic nie ma, stworzy pierszy wezel
        LastAdded = newNode;
    }
    else {
        LastAdded-> next = newNode; //za komórką LastAdded jest kolejna komórka
        LastAdded = newNode; //nowo dodana komórka jest teraz ostatnią komórką w tablicy
    }
}

void displayList() {
    Node* temp = head;
    while (temp != nullptr) {
        cout << "Key: " << temp->key << ", Data: " << temp->data << endl;
        temp = temp->next;
    }
}
int menu() {
    cout << "Wybierz opccje: " << endl;
    cout << "1  - dodaj nowy element " << endl;
    cout << "2  - usun element" << endl;
    cout << "3  - pokaz liste" << endl;
    cout << "4  - zmodyfikuj element" << endl;
    cout << "9  - wyjdz z programu" << endl;
}
void displayListToChoose() {
    int i = 1;
    Node* temp = head;
    while (temp != nullptr) {
        cout << i << '\t' << temp->key << '\t' << temp->data << endl;
        temp = temp->next;
        i++;
    }
}
int deleteElement(int numer) {
    Node* element = head;
    if (element == nullptr) {
        cout << "Tablica nie istnieje. " << endl;
        return 0;
    }
    else {
        for (int i = 1; i < numer; i++) {
            element = element->next;
        }
        Node* elementToRemove = element;
        return elementToRemove;
    }
}
void deleteElement2(Node* elementToRemove) {
    if (elementToRemove == head && elementToRemove->next == nullptr) {
        head = nullptr;
        LastAdded = nullptr;
        delete elementToRemove; // zwalniamy pamiec w liscie, za pomocą delete
    }
    else if (elementToRemove == head && elementToRemove->next != nullptr) {
        head = head->next;
        delete elementToRemove;
    }
    else if (elementToRemove == LastAdded) {
        Node* element = head;
        while (element != LastAdded) {
            element = element->next;
        }
        element->next = nullptr;
        LastAdded = element;
        delete elementToRemove;
    }
    else {
        Node* element = head;
        while (element != elementToRemove) {
            element = element->next;
        }
        element->next = elementToRemove->next;
        delete elementToRemove;
    }

}
void elementToModificate(int ToModificate) {
    Node* Modificate = head;
    for (int i = 1; i < ToModificate; i++) {
        Modificate = Modificate->next;
    }
    cout << "Podaj nowa wartosc dla key: " << endl;
        int newKey;
        cin >> newKey;
    cout << "Podaj nowa wartosc dla data: " << endl;
        string newData;
        cin >> newData;

        Modificate->key = newKey;
        Modificate->data = newData;
}



int main() {
    system("cls");

    int opcja;
    menu();
    cin >> opcja;

    switch (opcja) {
    case 1: {
        int n, key;
        string data;
        cout << "Enter the number of nodes: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            cout << "Enter key and data for node " << i + 1 << ": " << endl;
            cout << "Please write integer number: ";
            cin >> key;
            cout << "Please write any string: ";
            cin >> data;
            insertNode(key, data);
        }
        break;
    }
    case 2:{
        cout << "Podaj numer komorki, ktora chcesz usunac: " << endl;
        displayListToChoose();
        int numer;
        cin >> numer;
        Node* elementToRemove = deleteElement(numer);
        deleteElement2(Node* elementToRemove);
        displayList();
        break;
    }
    case 3: {
        cout << "The entire list:" << endl;
        displayList();
        break;
    }
    case 4: {
        cout << "Ktory element chcesz zmodyfikowac?" << endl;
        displayListToChoose();
        int ToModificate;
        cin >> ToModificate;
        elementToModificate(ToModificate);
        cout << "Aktualizacja listy: " << endl;
        displayListToChoose();
    }
    case 9: {
        return 0;
    }
          cout << "Aby przejsc dalej, wcisnij enter ( albo 2 razy :) ): ";
          cin.ignore();
          cin.get();
    
}

