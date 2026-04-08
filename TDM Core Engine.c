#include <stdio.h>
#include <string.h>

#define SIZE 8
#define MAX_FEED 50

struct Player {
    char name[50];
    int kills;
    char team;
};

struct Player players[SIZE];
struct Player tempPlayers[SIZE]; 

char killFeed[MAX_FEED][100];
int feedCount = 0;


void swap(struct Player *a, struct Player *b) {
    struct Player temp = *a;
    *a = *b;
    *b = temp;
}


int partition(int low, int high) {
    int pivot = tempPlayers[high].kills;
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(tempPlayers[j].kills > pivot) {
            i++;
            swap(&tempPlayers[i], &tempPlayers[j]);
        }
    }
    swap(&tempPlayers[i+1], &tempPlayers[high]);
    return i+1;
}

void quickSort(int low, int high) {
    if(low < high) {
        int pi = partition(low, high);
        quickSort(low, pi-1);
        quickSort(pi+1, high);
    }
}


void copyPlayers() {
    for(int i = 0; i < SIZE; i++) {
        tempPlayers[i] = players[i];
    }
}


void addFeed(int k, int v) {
    if(feedCount < MAX_FEED) {
        sprintf(killFeed[feedCount], "%s killed %s",
                players[k].name, players[v].name);
        feedCount++;
    }
}


void showPlayers() {
    printf("\n🎯 Players List:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d. %s (Team %c)\n", i+1, players[i].name, players[i].team);
    }
}


void display(int teamA, int teamB) {

    copyPlayers();          
    quickSort(0, SIZE-1);  

    printf("\n🎮 LIVE SCOREBOARD:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d. %s (Team %c) - %d kills\n",
               i+1, tempPlayers[i].name,
               tempPlayers[i].team,
               tempPlayers[i].kills);
    }

    printf("\n🔥 Team A: %d | Team B: %d\n", teamA, teamB);
}


void showFeed() {
    printf("\n💀 KILL FEED:\n");
    for(int i = 0; i < feedCount; i++) {
        printf("%s\n", killFeed[i]);
    }
}


void findMVP() {
    int max = 0;
    for(int i = 1; i < SIZE; i++) {
        if(players[i].kills > players[max].kills)
            max = i;
    }
    printf("\n🏆 MVP: %s (%d kills)\n", players[max].name, players[max].kills);
}

int main() {
    int teamA = 0, teamB = 0;
    int killer, victim;


printf("Enter Team A players:\n");
for(int i = 0; i < 4; i++) {
    printf("Enter Player %d (Team A): ", i+1);
    scanf(" %[^\n]", players[i].name);
    players[i].kills = 0;
    players[i].team = 'A';
}


printf("\nEnter Team B players:\n");
for(int i = 4; i < 8; i++) {
    printf("Enter Player %d (Team B): ", i-3);
    scanf(" %[^\n]", players[i].name);
    players[i].kills = 0;
    players[i].team = 'B';
}

    printf("\n🚀 Match Started!\n");

    while(teamA < 40 && teamB < 40) {

        showPlayers();

        printf("\nEnter Killer Number: ");
        scanf("%d", &killer);

        printf("Enter Victim Number: ");
        scanf("%d", &victim);

        killer--;
        victim--;

        if(killer < 0 || killer >= SIZE || victim < 0 || victim >= SIZE) {
            printf("❌ Invalid number!\n");
            continue;
        }

        
        if(players[killer].team == players[victim].team) {
            printf("⚠️ Same team kill not allowed!\n");
            continue;
        }

        players[killer].kills++;

        if(players[killer].team == 'A')
            teamA++;
        else
            teamB++;

        addFeed(killer, victim);

        display(teamA, teamB);
    }

    printf("\n🏁 MATCH OVER!\n");

    if(teamA >= 40)
        printf("🏆 Team A Wins!\n");
    else
        printf("🏆 Team B Wins!\n");

    showFeed();
    findMVP();

    return 0;
}