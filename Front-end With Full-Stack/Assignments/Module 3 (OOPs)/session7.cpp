
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Match
{
public:
    string team_a, team_b;
    int runs_a, runs_b;
};

// Task 1: Write six matches into file
void writeMatches()
{

    Match matches[] = {
        {"Lions", "Sharks", 182, 175},
        {"Tigers", "Eagles", 145, 150},
        {"Wolves", "Panthers", 190, 190},
        {"Falcons", "Bulls", 165, 140},
        {"Dragons", "Hawks", 210, 198},
        {"Kings", "Riders", 155, 160}};

    ofstream file("matches.txt");

    if (!file.is_open())
    {
        cout << "File opening failed!" << endl;
        return;
    }

    for (int i = 0; i < 6; i++)
    {
        file << matches[i].team_a << " "
             << matches[i].runs_a << " "
             << matches[i].team_b << " "
             << matches[i].runs_b << endl;
    }

    file.close();

    cout << "Matches saved successfully!" << endl;
}

// Task 2: Read and display matches
int readMatches(Match matches[])
{

    ifstream file("matches.txt");

    if (!file)
    {
        cout << "No matches saved yet" << endl;
        return 0;
    }

    int count = 0;

    while (count < 20 &&
           file >> matches[count].team_a >> matches[count].runs_a >> matches[count].team_b >> matches[count].runs_b)
    {

        count++;
    }

    file.close();

    return count;
}

// Display scorecard
void showScorecard()
{

    Match matches[20];

    int count = readMatches(matches);

    if (count == 0)
    {
        return;
    }

    cout << "\n----- CRICKET SCORECARD -----" << endl;

    for (int i = 0; i < count; i++)
    {

        if (matches[i].runs_a > matches[i].runs_b)
        {
            cout << matches[i].team_a << " "
                 << matches[i].runs_a << " beat "
                 << matches[i].team_b << " "
                 << matches[i].runs_b << endl;
        }
        else if (matches[i].runs_b > matches[i].runs_a)
        {
            cout << matches[i].team_b << " "
                 << matches[i].runs_b << " beat "
                 << matches[i].team_a << " "
                 << matches[i].runs_a << endl;
        }
        else
        {
            cout << matches[i].team_a << " "
                 << matches[i].runs_a << " vs "
                 << matches[i].team_b << " "
                 << matches[i].runs_b << " tied" << endl;
        }
    }
}

// Task 3: Add match using append mode
void addMatch()
{

    Match m;

    cout << "Enter Team A name: ";
    cin >> m.team_a;

    cout << "Enter Team A runs: ";
    cin >> m.runs_a;

    cout << "Enter Team B name: ";
    cin >> m.team_b;

    cout << "Enter Team B runs: ";
    cin >> m.runs_b;

    ofstream file("matches.txt", ios::app);

    if (!file.is_open())
    {
        cout << "File opening failed!" << endl;
        return;
    }

    file << m.team_a << " "
         << m.runs_a << " "
         << m.team_b << " "
         << m.runs_b << endl;

    file.close();

    cout << "Match added successfully!" << endl;
}

// Task 4: Find highest innings
void highestScore()
{

    Match matches[20];

    int count = readMatches(matches);

    if (count == 0)
    {
        return;
    }

    int highest = -1;
    string highestTeam;

    for (int i = 0; i < count; i++)
    {

        if (matches[i].runs_a > highest)
        {
            highest = matches[i].runs_a;
            highestTeam = matches[i].team_a;
        }

        if (matches[i].runs_b > highest)
        {
            highest = matches[i].runs_b;
            highestTeam = matches[i].team_b;
        }
    }

    cout << "\n----- HIGHEST SCORE -----" << endl;
    cout << "Team: " << highestTeam << endl;
    cout << "Runs: " << highest << endl;
}

int main()
{

    // Create initial match file
    writeMatches();

    int choice;

    do
    {

        cout << "\n===== CRICKET SCORECARD MENU =====" << endl;
        cout << "1. Show Scorecard" << endl;
        cout << "2. Add Match" << endl;
        cout << "3. Highest Score" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {

        case 1:
            showScorecard();
            break;

        case 2:
            addMatch();
            break;

        case 3:
            highestScore();
            break;

        case 4:
            cout << "Thank you!" << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 4);

    return 0;
}
