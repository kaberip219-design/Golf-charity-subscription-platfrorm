#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <algorithm>

using namespace std;

struct Score {
    int value;
    string date;
};

struct User {
    string name;
    string email;
    string password;
    string charity;
    int charityPercent;
    bool subscribed;
    vector<Score> scores;
    int winnings = 0;
};

vector<User> users;

vector<int> generateDraw() {
    vector<int> draw;

    while(draw.size() < 5) {

        int num = rand() % 45 + 1;

        if(find(draw.begin(), draw.end(), num) == draw.end()) {
            draw.push_back(num);
        }
    }

    return draw;
}

void registerUser() {

    User u;

    cout<<"Enter name: ";
    cin>>u.name;

    cout<<"Enter email: ";
    cin>>u.email;

    cout<<"Enter password: ";
    cin>>u.password;

    cout<<"Choose charity: ";
    cin>>u.charity;

    cout<<"Charity percentage (minimum 10): ";
    cin>>u.charityPercent;

    if(u.charityPercent < 10)
        u.charityPercent = 10;

    u.subscribed = false;

    users.push_back(u);

    cout<<"User registered successfully\n";
}

User* loginUser() {

    string email, password;

    cout << "Email: ";
    cin >> email;

    cout << "Password: ";
    cin >> password;

    for(int i = 0; i < users.size(); i++) {

        if(users[i].email == email && users[i].password == password) {
            cout << "Login successful\n";
            return &users[i];
        }
    }

    cout << "Invalid login\n";
    return NULL;
}

void subscribe(User &u) {

    if(u.subscribed) {
        cout<<"Already subscribed\n";
        return;
    }

    int plan;

    cout<<"1 Monthly (10)\n";
    cout<<"2 Yearly (100)\n";

    cin>>plan;

    u.subscribed = true;

    cout<<"Subscription activated\n";
}

void addScore(User &u) {

    Score s;

    cout<<"Enter score (1-45): ";
    cin>>s.value;

    if(s.value < 1 || s.value > 45){
        cout<<"Invalid score\n";
        return;
    }

    cout<<"Enter date: ";
    cin>>s.date;

    if(u.scores.size() == 5) {
        u.scores.erase(u.scores.begin());
    }

    u.scores.push_back(s);

    cout<<"Score added\n";
}

void viewScores(User &u) {

    cout<<"Your Scores:\n";

    for(int i = 0; i < u.scores.size(); i++) {
    Score s = u.scores[i];
    cout << s.value << " " << s.date << "\n";
}
}

void runDraw() {

    vector<int> draw = generateDraw();

    cout<<"\nDraw numbers: ";

    for(int i = 0; i < draw.size(); i++) {
        cout << draw[i] << " ";
    }

    cout << "\n";

    int subscribers = 0;

    for(int i = 0; i < users.size(); i++) {
        if(users[i].subscribed)
            subscribers++;
    }

    int totalPool = subscribers * 10;

    int match5 = totalPool * 0.40;
    int match4 = totalPool * 0.35;
    int match3 = totalPool * 0.25;

    for(int i = 0; i < users.size(); i++) {

        User &u = users[i];
        int matches = 0;

        for(int j = 0; j < u.scores.size(); j++) {

            if(find(draw.begin(), draw.end(), u.scores[j].value) != draw.end())
                matches++;
        }

        if(matches >= 5) {
            u.winnings += match5;
            cout<<u.name<<" won jackpot "<<match5<<"\n";
        }
        else if(matches == 4) {
            u.winnings += match4;
            cout<<u.name<<" won "<<match4<<"\n";
        }
        else if(matches == 3) {
            u.winnings += match3;
            cout<<u.name<<" won "<<match3<<"\n";
        }
    }
}

void userMenu(User &u) {

    int choice;

    while(true) {

        cout<<"\nUser Menu\n";
        cout<<"1 Subscribe\n";
        cout<<"2 Add Score\n";
        cout<<"3 View Scores\n";
        cout<<"4 View Winnings\n";
        cout<<"5 Logout\n";

        cin>>choice;

        if(choice==1) subscribe(u);
        else if(choice==2) addScore(u);
        else if(choice==3) viewScores(u);
        else if(choice==4) cout<<"Total winnings: "<<u.winnings<<"\n";
        else break;
    }
}

void adminMenu() {

    int choice;

    while(true) {

        cout<<"\nAdmin Panel\n";
        cout<<"1 Run Monthly Draw\n";
        cout<<"2 View Users\n";
        cout<<"3 Exit\n";

        cin>>choice;

        if(choice==1) runDraw();

        else if(choice==2) {

            for(int i = 0; i < users.size(); i++) {

                User &u = users[i];

                cout<<u.name<<" "<<u.email<<" Winnings "<<u.winnings<<"\n";
            }
        }

        else break;
    }
}


int main() {
   srand(time(0));  
    int choice;

    while(true) {

        cout<<"\nGolf Charity Platform\n";

        cout<<"1 Register\n";
        cout<<"2 Login\n";
        cout<<"3 Admin\n";
        cout<<"4 Exit\n";

        cin>>choice;

        if(choice==1) registerUser();

        else if(choice==2) {

            User* u = loginUser();

            if(u != NULL)
                userMenu(*u);
        }

        else if(choice==3) adminMenu();

        else if(choice==4) break;

        else cout<<"Invalid choice\n";
    }

    return 0;
}
