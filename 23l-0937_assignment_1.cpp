#include <iostream>
#include <cstring>
#include <string>
#include "list.h"
#include "stacks.h"
#include <random>
#include <windows.h>
using namespace std;


void setConsoleColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

class card {
private:
    char suits;
    int rank;
    bool faceup=false;
public:
    card() : suits(' '), rank(' ') {}
    card(char suit, char rk) {
        suits = suit;
        rank = rk;
    }
    void setface() {
        faceup = 1;
    }

    void resetface() {
        faceup = 0;
    }

    bool isking() {
        return rank == 13;
    }

    void print() const {
        
        if (faceup) {
            if (suits == 'D' || suits == 'H') {
                setConsoleColor(4);
            }
            else {
                setConsoleColor(7);
            }

            if (rank == 1) {
                cout << "A";
            }
            else if (rank == 11) {
                cout << "J";
            }
            else if (rank == 12) {
                cout << "Q";
            }
            else if (rank == 13) {
                cout << "K";
            }
            else {
                cout << rank;
            }
            SetConsoleOutputCP(CP_UTF8);
            switch (suits) {
            case 'S': cout<<u8"♠"; break;
            case 'H': cout<<u8"♥"; break;
            case 'D': cout<<u8"♦"; break;
            case 'C': cout<<u8"♣"; break;
            }
            
        }
        else {
            cout << "[ ]";
        }
        setConsoleColor(7); 
    }

    bool validcard(card c2) { // attach c1 with c2
        if (rank == c2.rank-1) {
            if (suits == 'H' || suits == 'D') {
                if (c2.suits == 'C' || c2.suits == 'S') {
                    return 1;
                }
            }
            else if (suits == 'C' ||suits == 'S') {
                if (c2.suits == 'H' || c2.suits == 'D') {
                    return 1;
                }
            }
        }
        return 0;
    }

    bool validcardfoundation() { 
        if (rank == 1) {
            return 1;
        }
        return 0;
    }

    bool validcardfoundation(card c1) { 
        if (rank>c1.rank && suits==c1.suits) {
            return 1;
        }
        return 0;
    }
};

template <typename t>
class Game {
private:
    list<card> coloum[7];
    card* deck[52];
    stack<card> foundation[4];
    stack<card> draw;
    stack<card> wastepile;
public:
    Game() {
        for (int i = 0; i < 52; i++) {
            if (i < 13) {
                deck[i] = new card('S', i + 1); // Spades: 1 to 13
            }
            else if (i < 26) {
                deck[i] = new card('H', i - 12); // Hearts: 1 to 13
            }
            else if (i < 39) {
                deck[i] = new card('D', i - 25); // Diamonds: 1 to 13
            }
            else {
                deck[i] = new card('C', i - 38); // Clubs: 1 to 13
            }
        }
    }

    void printdeck() {
        for (int i = 0; i < 52; i++) {
            deck[i]->print();
            cout << endl;
        }
    }

    void shuffledeck() {
        random_device rd;
        mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0, 51);
        for (int i = 0; i < 26; i++) {
            int random_int1 = dist(gen);
            int random_int2 = dist(gen);
            swap(deck[random_int1], deck[random_int2]);
        }
        int count = 0;
        for (int i = 0; i < 7; i++) {
            for (int j = i; j < 7; j++) {
                coloum[6 - i].insertstart(*deck[count++]);
            }
            coloum[6 - i].topval().setface();
        }
        for (int i = count; i < 52; i++) {
            draw.push(*deck[i]);
        }
        

    }
    void print() {

        cout << "Stack \t\t Waste \t\t\t Foundation 1\t Foundation 2\t Foundation 3\t Foundation 4" << endl;

        if (!draw.isempty()) {
            draw.Top().print();
        }
        else {
            cout << "[ ]";
        }
        cout << "\t\t";

        if (!wastepile.isempty()) {
            wastepile.Top().print();
        }
        else {
            cout << "[ ]";
        }
        cout << "\t\t\t";

        for (int i = 0; i < 4; i++) {
            if (!foundation[i].isempty()) {
                foundation[i].Top().print();
            }
            else {
                cout << "[ ]";
            }
            cout << "\t\t  ";
        }
        cout << endl;
        cout << "(" << draw.sizeis() << " cards)\t";
        cout << "(" << wastepile.sizeis() << " cards)\t\t ";
        for (int i = 0; i < 4; i++) {
            cout << "(" << foundation[i].sizeis() << " cards) \t  ";
        }
        cout << endl<<endl;
        for (int i = 0; i < 7; i++) {
            cout << "Column " << i + 1 <<"\t    ";
        }
        cout << endl;
        for (int i = 0; i < 7; i++) {
            cout << " (" << coloum[i].getsize() << " cards)" << "\t    ";
        }
        cout << endl;
        int max_size = 0;
        for (int i = 0; i < 7; i++) {
            if (coloum[i].getsize() > max_size) {
                max_size = coloum[i].getsize();
            }
        }

        for (int row = 0; row < max_size; row++) {
            for (int col = 0; col < 7; col++) {
                auto it = coloum[col].begin();
                int r;
                for (r = 0; r < row && it!=coloum[col].end() ; ++r) {
                    ++it;
                }
                if (r < coloum[col].getsize()) {
                    (*it).print();
                }
                cout << "\t\t   ";
            }
            cout << endl;
        }
    }

    bool movcoltocol(int source, int destination, int num) {
        if (coloum[source - 1].getsize() >= num) {
            if (coloum[destination - 1].IsEmpty()) {
                if (coloum[source - 1].getnfromtail(num).isking()) {
                    if (move_cards(coloum[source - 1], coloum[destination - 1], num)) {
                        // If the source column is not empty, turn the top card face up
                        if (!coloum[source - 1].IsEmpty()) {
                            coloum[source - 1].topval().setface();
                        }
                        return true;
                    }
                }
            }
            else if (coloum[source - 1].getnfromtail(num).validcard(coloum[destination - 1].topval())) {
                if (move_cards(coloum[source - 1], coloum[destination - 1], num)) {
                    // If the source column is not empty, turn the top card face up
                    if (!coloum[source - 1].IsEmpty()) {
                        coloum[source - 1].topval().setface();
                    }
                    return true;
                }
            }
        }
        return false;
    }

    bool movcoltofound(int source, int foundationnum) {
        if (!coloum[source - 1].IsEmpty()) {
            if (foundation[foundationnum - 1].isempty()) {
                if (coloum[source - 1].getnfromtail(1).validcardfoundation()) {
                    foundation[foundationnum-1].push(coloum[source - 1].topval());
                    coloum[source - 1].deletefromend();
                    if (!coloum[source - 1].IsEmpty()) {
                        coloum[source - 1].topval().setface();
                    }
                    return true;
                }
            }
            else {
                if (coloum[source - 1].getnfromtail(1).validcardfoundation(foundation[foundationnum-1].Top())) {
                    foundation[foundationnum-1].push(coloum[source - 1].topval());
                    coloum[source - 1].deletefromend();
                    if (!coloum[source - 1].IsEmpty()) {
                        coloum[source - 1].topval().setface();
                    }
                    return true;
                }
            }
        }
        return false;
    }

    bool stacktowaste() {
        if (!draw.isempty()) {
            draw.Top().setface();
            wastepile.push(draw.Top());
            draw.pop();
            return 1;
        }
        return 0;
    }

    bool emptywaste() {
        if (draw.isempty()) {
            int size = wastepile.sizeis();
            for (int i = 0; i < size; i++) {
                
                wastepile.Top().resetface();
                draw.push(wastepile.Top());
                wastepile.pop();

            }
            return 1;
        }
        return 0;
    }

    bool movwastetofoundation(int num) {
        if (!wastepile.isempty()) {
            if (foundation[num-1].isempty()) {
                if (wastepile.Top().validcardfoundation()) {
                    foundation[num-1].push(wastepile.Top());
                    wastepile.pop();
                    return 1;
                }
            }
            else {
                if (wastepile.Top().validcardfoundation(foundation[num-1].Top())) {
                    foundation[num-1].push(wastepile.Top());
                    wastepile.pop();
                    return 1;
                }
            }

        }
        return 0;
    }

    bool movwastetocol(int colnum) {
        if (!wastepile.isempty()) {
            if (wastepile.Top().validcard(coloum[colnum-1].getnfromtail(1))) {
                coloum[colnum-1].addatend(wastepile.Top());
                wastepile.pop();
                return 1;
            }
        }
        return 0;
    }

    // Undo functions

    void undoemptywaste() {
        if (!draw.isempty()) {
            int size = draw.sizeis();
            for (int i = 0; i <size ; i++) {
                draw.Top().setface();
                wastepile.push(draw.Top());
                draw.pop();

            }
        }
    }

    void undomovwastetocol(int colnum) {
        if (!coloum[colnum - 1].IsEmpty()) {
            wastepile.push(coloum[colnum - 1].topval());
            coloum[colnum - 1].deletefromend();
        }
    }

    void undomovcoltofound(int source, int foundationnum) {
        if (!foundation[foundationnum - 1].isempty()) {
            if (!coloum[source - 1].IsEmpty()) {
                coloum[source - 1].topval().resetface();
            }
            coloum[source - 1].addatend(foundation[foundationnum - 1].Top());
            foundation[foundationnum - 1].pop();
            if (!coloum[source - 1].IsEmpty()) {
                coloum[source - 1].topval().setface();
            }
        }
    }

    void undomovwastetofound(int foundationnum) {
        if (!foundation[foundationnum - 1].isempty()) {
            wastepile.push(foundation[foundationnum - 1].Top());
            foundation[foundationnum - 1].pop();
        }
    }


    void undostacktowaste() {
        if (!wastepile.isempty()) {
            draw.push(wastepile.Top());
            draw.Top().resetface();
            wastepile.pop();
        }
    }


    void undomovcoltocol(int source, int destination, int num) {
        stack<card> tempStack;

        if (!coloum[source - 1].IsEmpty()) {
            coloum[source - 1].topval().resetface();
        }
        for (int i = 0; i < num; i++) {
            tempStack.push(coloum[destination - 1].topval());
            coloum[destination - 1].deletefromend();
        }

        while (!tempStack.isempty()) {
            coloum[source - 1].addatend(tempStack.Top());
            tempStack.pop();
        }
    }

    bool iswin() {
        if (!foundation[0].isempty() && !foundation[1].isempty() && !foundation[2].isempty() && !foundation[3].isempty()) {
            if (foundation[0].Top().isking() && foundation[1].Top().isking() && foundation[2].Top().isking() && foundation[3].Top().isking()) {
                return 1;
            }
        }
        return 0;
    }
    ~Game() {
        for (int i = 0; i < 52; i++) {
            delete deck[i];
        }
    }
};
class command {
private:
    Game<card>& game;
    stack<string> history;

public:
    command(Game<card>& g) : game(g) {}
    
    void rungame() {
        game.print();
        string s;
        while (true) {
            bool move1 = true;
            cout << "Enter command: ";
            getline(cin, s);

            if (s[0] =='e' && s[1]=='x') {
                break;
            }
            else if (s[0] == 'm' || s[0] == 'M') {
                char srctype = 0, desttype = 0;
                int srcnum = 0, destnum = 0, num = 0;
                if (sscanf_s(s.c_str(), "m %c%d,%c%d,%d", &srctype, sizeof(char), &srcnum, &desttype, sizeof(char), &destnum, &num) != 5) {
                    cout << "Invalid command format!" << endl;
                }
                else {
                    bool move = false;
                    if (srctype == 'c' && desttype == 'c') {
                        if (srcnum > 0 && srcnum < 8 && destnum>0 && destnum < 8) {
                            move = game.movcoltocol(srcnum, destnum, num);
                        }
                    }
                    else if (srctype == 'w' && desttype == 'c') {
                        if (destnum > 0 && destnum < 8) {
                            move = game.movwastetocol(destnum);
                        }
                    }
                    else if (srctype == 'c' && desttype == 'f') {
                        if (srcnum > 0 && srcnum < 8 && destnum>0 && destnum < 5) {
                            move = game.movcoltofound(srcnum, destnum);
                        }
                    }
                    else if (srctype == 'w' && desttype == 'f') {
                        if (destnum > 0 && destnum < 5) {
                            move = game.movwastetofoundation(destnum);
                        }
                    }
                    
                    else {
                        cout << endl << " Invalid move: " << endl;
                    }
                    if (!move) {
                        cout << endl << " Command not possible: " << endl;
                    }
                    
                    if (move) {
                        if (iswingame()) {
                            cout <<endl<<endl<< "CONGRATS YOU WON THE GAME:"<<endl<<endl;
                        }
                    }
                }
                

                
            }
            else if (s[0] == 'e') {
                move1 = false;
                move1 = game.emptywaste();
            }
            else if (s[0] == 'd') {
                move1 = false;
                move1 = game.stacktowaste();
            }
            else if (s[0] == 'z') {
                //call undo function in command class which calls undo function in game class 
                if (!history.isempty()) {
                    string todo;
                    todo = history.Top();
                    history.pop();
                    undo(todo);
                }
                else {
                    cout << endl << "command not possible" << endl;
                }
            }
            else {
                cout << endl<<" invalid move: " << endl;
            }

            if (!move1) {
                cout << endl << " Command not possible: " << endl;
            }
            else if(s[0]!='z') {
                history.push(s);
            }
            game.print();
            cout << endl << endl;
        }
    }

    void undo(string s) {
        if (s[0] == 'm' || s[0] == 'M') {
            char srctype = 0, desttype = 0;
            int srcnum = 0, destnum = 0, num = 0;
            if (sscanf_s(s.c_str(), "m %c%d,%c%d,%d", &srctype, sizeof(char), &srcnum, &desttype, sizeof(char), &destnum, &num) != 5) {
                cout << "Invalid command format!" << endl;
            }
            else {
                if (srctype == 'c' && desttype == 'c') {
                    game.undomovcoltocol(srcnum, destnum, num);
                }
                else if (srctype == 'w' && desttype == 'c') {
                    game.undomovwastetocol(destnum);
                }
                else if (srctype == 'c' && desttype == 'f') {
                    game.undomovcoltofound(srcnum, destnum);
                }
                else if (srctype == 'w' && desttype == 'f') {
                    game.undomovwastetofound(destnum);
                }
            }



        }
        else if (s[0] == 'e') {
            game.undoemptywaste();
        }
        else if (s[0] == 'd') {
            game.undostacktowaste();
        }
    }

    bool iswingame() {
        return game.iswin();
    }

};

int main() {
    Game<card> G1;
    G1.shuffledeck();
    command cmd(G1);
    cmd.rungame();

    return 0;
}
