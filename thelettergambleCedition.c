//C Presents

//The Letter Gamble (C Edition)
//Digital Slot machine


#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

void spin_row(char row[3]) {
    const char letters[5] = {'A', 'B', 'C', 'D', 'E'};
    for (int i = 0; i < 3; i++) {
        row[i] = letters[rand() % 5];
    }
}

void print_row(const char row[3]) {
    printf("---------\n");
    printf("%c | %c | %c\n", row[0], row[1], row[2]);
    printf("---------\n");
}

int get_payout(const char row[3], int bet) {
    if (row[0] == row[1] && row[1] == row[2]) {
        if (row[0] == 'A') {
            return bet * 3;
        } else if (row[0] == 'B') {
            return bet * 4;
        } else if (row[0] == 'C') {
            return bet * 5;
        } else if (row[0] == 'D') {
            return bet * 10;
        } else if (row[0] == 'E') {
            return bet * 20;
        }
    }
    return 0;
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    int balance = 100;
    char row[3];
    int bet;
    char play_again;

    srand((unsigned int)time(NULL));

    printf("-The Letter Gamble-\n");
    printf("-------------------\n");
    printf("Letters: A B C D E \n");
    printf("-------------------\n");

    while (balance > 0) {
        printf("Current Balance: $%d\n", balance);
        printf("Place your bets here: ");

        if (scanf("%d", &bet) != 1) {
            printf("wrong bet dude, i said the VALID bet\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        if (bet > balance) {
            printf("Insufficient Funds\n");
            continue;
        }

        if (bet <= 0) {
            printf("bet must be GREATER than 0\n");
            continue;
        }

        balance -= bet;

        spin_row(row);
        printf("Spinning...\n\n");
        print_row(row);

        int payout = get_payout(row, bet);

        if (payout > 0) {
            printf("You won $%d, so GG moment\n", payout);
        } else {
            printf("Sorry, you've lost this round\n");
        }

        balance += payout;

        if (balance <= 0) {
            break;
        }

        printf("Do you want to spin again? (Y/N): ");
        if (scanf(" %c", &play_again) != 1) {
            break;
        }
        clear_input_buffer();

        play_again = (char)toupper((unsigned char)play_again);

        if (play_again != 'N') {
            continue;
        }

        if (play_again != 'Y') {
            break;
        }
    }

    printf("Game's over, Your final balance is $%d and try it again\n", balance);

    return 0;
}


// NOTE - please do not mess or clean this code up because if you do that, this will not work