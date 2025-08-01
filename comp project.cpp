
#include<stdio.h>
#include<conio.h>
#include<unistd.h>
#include<stdlib.h> 
#include<string.h>

struct Questions {
    char que[200];
    char o1[20];
    char o2[20];
    char o3[20];
    char ans;
} a1[50];

struct login {
    char user[20];
    char password[20];
} log;

void admin();
void player();

int main() {
    system("cls");
    int n;
    FILE *sp;
    //To change login info, remove the '/*' and '*/' and input login username and password respectively.
    /*sp=fopen("login.txt","w");
    scanf("%s%s",log.user,log.password);
    
    fprintf(sp,"%s %s",log.user,log.password);
    fclose(sp); */
    char u[20], pass[20], yu;
    system("COLOR 03");
    printf("\t\t\t\t\t\tWelcome to Quiz Game!\n ");
    printf("\nPress the corresponding key based on who you are to the system:\n");
    printf("1.Quizmaster\n2.Player\n(Press 3 to Exit)\n");
    scanf("%d", &n);

    if (n == 1) {
        system("cls");

        sp = fopen("login.txt", "r");
        fscanf(sp, "%s %s", log.user, log.password);

        printf("\n Enter Username:");
        scanf("%s", u);
        printf("\n Enter Password:");
        scanf("%s", pass);
        if (strcmp(u, log.user) == 0 && strcmp(pass, log.password) == 0) {
            admin();
        } else {
            printf("\n Incorrect Data Entered. Press Enter Key to return to Main Menu...");
            fflush(stdin);
            scanf("%c", &yu);
            if (yu == '\n') {
                main();
            }
        }
        fclose(sp);
    }
    if (n == 2) {
        player();
    }
    if (n == 3) {
        exit(1);
    }
    return 0;
}

void admin() {
    system("cls");
    FILE *fp;
    char c;
    int i = 0, action;

    printf("\nWhat Action do you want to perform?\n");
    printf("\n1.Enter New Set Of Questions\n2.View Questions\n3.Go Back\n");
    scanf("%d", &action);

    if (action == 1) {
        system("cls");
        fp = fopen("que.txt", "w");
        if (fp == NULL) {
            printf("Error opening file for writing.\n");
            return;
        }

        printf("\n Enter your question, options and the right answer\n");
        do {
            printf("\nQuestion: ");
            fflush(stdin);
            fgets(a1[i].que, sizeof(a1[i].que), stdin);
            a1[i].que[strcspn(a1[i].que, "\n")] = 0; 

            printf("\nOption A: ");
            scanf("%s", a1[i].o1);

            printf("\nOption B: ");
            scanf("%s", a1[i].o2);

            printf("\nOption C: ");
            scanf("%s", a1[i].o3);

            printf("\nAnswer: ");
            fflush(stdin);
            scanf("%c", &a1[i].ans);

            fprintf(fp, "%s\n%s\n%s\n%s\n%c\n", a1[i].que, a1[i].o1, a1[i].o2, a1[i].o3, a1[i].ans);

            printf("\nDo you want to enter more? (Y/N): ");
            fflush(stdin);
            scanf("%c", &c);
            i++;

        } while (c == 'Y' || c == 'y');

        fclose(fp);
        admin();
    }
    if (action == 2) {
        i = 0;
        system("cls");
        fp = fopen("que.txt", "r");
        if (fp == NULL) {
            printf("Error opening file for reading.\n");
            return;
        }

        printf("\n In Format:\nQuestion; Option A; Option B; Option C; Correct Answer...\n");

        while (fgets(a1[i].que, sizeof(a1[i].que), fp) != NULL) {
            a1[i].que[strcspn(a1[i].que, "\n")] = 0;
            fgets(a1[i].o1, sizeof(a1[i].o1), fp);
            a1[i].o1[strcspn(a1[i].o1, "\n")] = 0;
            fgets(a1[i].o2, sizeof(a1[i].o2), fp);
            a1[i].o2[strcspn(a1[i].o2, "\n")] = 0;
            fgets(a1[i].o3, sizeof(a1[i].o3), fp);
            a1[i].o3[strcspn(a1[i].o3, "\n")] = 0;
            fscanf(fp, " %c\n", &a1[i].ans); 

            printf("\n%s; %s; %s; %s; %c...\n", a1[i].que, a1[i].o1, a1[i].o2, a1[i].o3, a1[i].ans);
            i++;
        }

        fclose(fp);
        fflush(stdin);

        scanf("%c", &c);

        if (c == '\n') {
            admin();
        }
    }
    if (action == 3) {
        main();
    }
}

void player() {
    system("cls");
    FILE *fx;
    int r, b = 0, pi, err[10] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1}, t = 0, p = 0;
    char answer, l;
    int count = 0, s = 0;

    fx = fopen("que.txt", "r");
    if (fx == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }

    
    while (fgets(a1[s].que, sizeof(a1[s].que), fx) != NULL) {
        a1[s].que[strcspn(a1[s].que, "\n")] = 0; 
        fgets(a1[s].o1, sizeof(a1[s].o1), fx);
        a1[s].o1[strcspn(a1[s].o1, "\n")] = 0;
        fgets(a1[s].o2, sizeof(a1[s].o2), fx);
        a1[s].o2[strcspn(a1[s].o2, "\n")] = 0;
        fgets(a1[s].o3, sizeof(a1[s].o3), fx);
        a1[s].o3[strcspn(a1[s].o3, "\n")] = 0;
        fscanf(fx, " %c\n", &a1[s].ans); 
        s++; 
    }
    fclose(fx);

    if (s == 0) {
        printf("No questions available. Please ask the Quizmaster to add questions.\n");
        printf("Press Enter to go back to the main menu.\n");
        fflush(stdin);
        scanf("%c", &l);
        if (l == '\n') {
            main();
        }
        return;
    }

    while (p < 10 && p < s) { 
        do {
            r = rand() % s; 
            b = 0;
            for (pi = 0; pi < t; pi++) {
                if (err[pi] == r) {
                    b = 1;
                    break;
                }
            }
        } while (b == 1); 

        printf("\nYour Question is:\n");
        printf("%s\nA. %s\nB. %s\nC. %s\n", a1[r].que, a1[r].o1, a1[r].o2, a1[r].o3);
        printf("\nEnter your Answer (A, B, C): ");
        fflush(stdin);
        scanf("%c", &answer);

        
        if (answer == a1[r].ans || answer == a1[r].ans + 32 || answer == a1[r].ans - 32) {
            count++; 
        }

        err[t] = r; 
        t++; 
        p++; 
    }

    printf("\nYou answered %d/%d question/s correctly!\n", count, p);
    printf("\nPress Enter to go back\n");
    fflush(stdin);
    scanf("%c", &l);
    if (l == '\n') {
        main();
    }
}







