#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>
#include <climits>
using namespace std;

// ---------------- PLAYER CLASS ----------------
class Player {
public:
    string name;
    int money;
    vector<int> cards;
    bool active;

    Player(string n, int m) {
        name = n;
        money = m;
        active = true;
    }

    void clearCards() {
        cards.clear();
    }

    bool isEligible() {
        return money >= 100;
    }

    void deduct(int amt) {
        money -= amt;
    }

    void addMoney(int amt) {
        money += amt;
    }
};

// ---------------- GAME CLASS ----------------
class Game {
private:
    vector<Player> players;
    int pot;
    int currentBet;
    mt19937 gen;

public:
    Game() {
        gen.seed(time(0));
    }

    // Card value
    int cardValue(int x) {
        if (x == 11) return 15;
        if (x == 12) return 20;
        if (x == 13) return 25;
        if (x == 14) return 30;
        return x;
    }

    string cardName(int x) {
        if (x == 11) return "J";
        if (x == 12) return "Q";
        if (x == 13) return "K";
        if (x == 14) return "A";
        return to_string(x);
    }

    vector<int> sortCards(vector<int> v) {
        sort(v.begin(), v.end());
        return v;
    }

    bool isTrail(vector<int> c) {
        return (c[0] == c[1] && c[1] == c[2]);
    }

    bool isSequence(vector<int> c) {
        if (c[0] == 2 && c[1] == 3 && c[2] == 14) return true;
        return (c[0] + 1 == c[1] && c[1] + 1 == c[2]);
    }

    bool isPair(vector<int> c) {
        return (c[0] == c[1] || c[1] == c[2] || c[0] == c[2]);
    }

    int getRank(vector<int> c) {
        c = sortCards(c);
        if (isTrail(c)) return 4;
        if (isSequence(c)) return 3;
        if (isPair(c)) return 2;
        return 1;
    }

    int compareHands(vector<int> a, vector<int> b) {
        a = sortCards(a);
        b = sortCards(b);

        int r1 = getRank(a);
        int r2 = getRank(b);

        if (r1 != r2) return (r1 > r2) ? 1 : -1;

        // Pair logic
        if (r1 == 2) {
            int pairA, kickerA;
            int pairB, kickerB;

            if (a[0] == a[1]) { pairA = a[0]; kickerA = a[2]; }
            else { pairA = a[1]; kickerA = a[0]; }

            if (b[0] == b[1]) { pairB = b[0]; kickerB = b[2]; }
            else { pairB = b[1]; kickerB = b[0]; }

            if (cardValue(pairA) != cardValue(pairB))
                return (cardValue(pairA) > cardValue(pairB)) ? 1 : -1;

            return (cardValue(kickerA) > cardValue(kickerB)) ? 1 : -1;
        }

        for (int i = 2; i >= 0; i--) {
            if (cardValue(a[i]) != cardValue(b[i]))
                return (cardValue(a[i]) > cardValue(b[i])) ? 1 : -1;
        }

        return 0;
    }

    int activePlayers() {
        int cnt = 0;
        for (auto &p : players)
            if (p.active) cnt++;
        return cnt;
    }

    void setup() {
        int n;
        cout << "Enter number of players: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            string name;
            int money;
            cout << "Enter name and starting money: ";
            cin >> name >> money;
            players.push_back(Player(name, money));
        }
    }

    bool checkGameOver() {
        int count = 0;
        for (auto &p : players)
            if (p.isEligible()) count++;

        if (count < 2) {
            cout << "\n  Game Over! Not enough players.\n";
            cout << "\n--- Final Balances ---\n";
            for (auto &p : players)
                cout << p.name << ": " << p.money << endl;
            return true;
        }
        return false;
    }

    int calculateBaseBet() {
        int minMoney = INT_MAX;

        for (auto &p : players) {
            if (p.isEligible())
                minMoney = min(minMoney, p.money);
        }

        int baseBet = minMoney / 20;
        baseBet = ((baseBet + 5) / 10) * 10;
        if (baseBet < 10) baseBet = 10;

        return baseBet;
    }

    void distributeCards() {
        uniform_int_distribution<> dist(2, 14);

        for (auto &p : players) {
            if (!p.active) continue;
            for (int i = 0; i < 3; i++)
                p.cards.push_back(dist(gen));
        }
    }

    void showCards() {
        cout << "\n--- Cards ---\n";
        for (auto &p : players) {
            if (!p.active) continue;
            cout << p.name << ": ";
            for (auto c : p.cards)
                cout << cardName(c) << " ";
            cout << endl;
        }
    }

    void playRound() {
        if (checkGameOver()) return;

        pot = 0;
        int baseBet = calculateBaseBet();
        currentBet = baseBet;

        cout << "\n--- NEW ROUND ---\n";
        cout << "Base Bet: " << baseBet << endl;

        for (auto &p : players) {
            p.clearCards();

            if (!p.isEligible()) {
                p.active = false;
                cout << p.name << " is OUT (money < 100)\n";
                continue;
            }

            if (p.money < baseBet) {
                p.active = false;
                cout << p.name << " cannot afford base bet\n";
                continue;
            }

            p.active = true;
            p.deduct(baseBet);
            pot += baseBet;
        }

        distributeCards();
        showCards();

        int winnerIndex = -1;

        while (true) {
            for (int i = 0; i < players.size(); i++) {

                if (!players[i].active) continue;

                if (activePlayers() == 1) {
                    for (int j = 0; j < players.size(); j++)
                        if (players[j].active)
                            winnerIndex = j;
                    break;
                }

                cout << "\n" << players[i].name << " purse: " << players[i].money << endl;

                if (activePlayers() == 2)
                    cout << "1. Fold\n2. Bet\n3. Show\nChoice: ";
                else
                    cout << "1. Fold\n2. Bet\nChoice: ";

                int choice;
                cin >> choice;

                if (choice == 1) {
                    players[i].active = false;
                }
                else if (choice == 2) {
                    int bet;
                    cout << "Enter bet (>= " << currentBet << "): ";
                    cin >> bet;

                    if (bet < currentBet || bet > players[i].money) {
                        cout << "Invalid bet! Out.\n";
                        players[i].active = false;
                        continue;
                    }

                    players[i].deduct(bet);
                    pot += bet;
                    currentBet = bet;
                }
                else if (choice == 3 && activePlayers() == 2) {

                    vector<int> idx;
                    for (int j = 0; j < players.size(); j++)
                        if (players[j].active) idx.push_back(j);

                    int p1 = idx[0], p2 = idx[1];

                    players[i].deduct(currentBet);
                    pot += currentBet;

                    cout << "\n--- SHOW ---\n";

                    cout << players[p1].name << ": ";
                    for (auto c : players[p1].cards)
                        cout << cardName(c) << " ";

                    cout << "\n" << players[p2].name << ": ";
                    for (auto c : players[p2].cards)
                        cout << cardName(c) << " ";

                    cout << endl;

                    int result = compareHands(players[p1].cards, players[p2].cards);
                    winnerIndex = (result == 1) ? p1 : p2;

                    break;
                }
                else {
                    cout << "Invalid choice!\n";
                    i--;
                }
            }

            if (winnerIndex != -1) break;
        }

        players[winnerIndex].addMoney(pot);

        cout << "\nWINNER: " << players[winnerIndex].name << "(Won: " << pot << ")\n";

        cout << "\n--- Player Balances ---\n";
        for (auto &p : players)
            cout << p.name << ": " << p.money << endl;
    }

    void start() {
        setup();

        while (true) {
            playRound();

            cout << "\nPlay again? (1 = Yes, 0 = No): ";
            int again;
            cin >> again;

            if (again == 0) break;
        }
    }
};

// ---------------- MAIN ----------------
int main() {
    Game g;
    g.start();
    return 0;
}
