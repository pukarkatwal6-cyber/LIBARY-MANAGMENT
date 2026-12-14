/*
 * LibraNova - Multi-Media Library Management System
 * BIT First Semester C Project
 *
 * Console C backend with binary file storage.
 * Supports physical and digital media, built-in and custom categories,
 * inventory, member registration, lending/returns, and digital access logs.
 *
 * Compile: gcc main.c -o libranova
 * Run:     .\libranova.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#define TITLE_LEN 100
#define CREATOR_LEN 80
#define CATEGORY_LEN 40
#define FORMAT_LEN 40
#define PLATFORM_LEN 40
#define MEMBER_NAME_LEN 80
#define EMAIL_LEN 80
#define DATA_DIR "data"

#define MEDIA_FILE DATA_DIR "/media.dat"
#define MEMBER_FILE DATA_DIR "/members.dat"
#define LOAN_FILE DATA_DIR "/loans.dat"

typedef struct {
    int id;
    char title[TITLE_LEN];
    char creator[CREATOR_LEN];       /* author, director, artist, developer */
    char category[CATEGORY_LEN];     /* Books, Movies, Songs, Games, or custom */
    char format[FORMAT_LEN];         /* paperback, DVD, MP3, digital, etc. */
    char platform[PLATFORM_LEN];     /* PC, PlayStation, web, N/A */
    int releaseYear;
    int isDigital;                   /* 0 = physical, 1 = digital */
    int totalCopies;
    int availableCopies;
    int active;
} Media;

typedef struct {
    int id;
    char name[MEMBER_NAME_LEN];
    char email[EMAIL_LEN];
    int active;
} Member;

typedef struct {
    int id;
    int mediaId;
    int memberId;
    int isDigitalAccess;             /* 0 = physical loan, 1 = digital access */
    char startDate[20];
    char dueDate[20];
    int returned;
    int active;
} Loan;

void createDataDirectory(void);
void clearInput(void);
void readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int min, int max);
void copyText(char *dest, const char *src, size_t size);
int nextId(const char *filename, size_t recordSize);
void addMedia(void);
void listMedia(void);
void searchMedia(void);
void addMember(void);
void listMembers(void);
void checkoutMedia(void);
void returnMedia(void);
void listTransactions(void);
void showDashboard(void);
void showReports(void);
void editMedia(void);
void deactivateMedia(void);
void pauseScreen(void);
int findMediaById(int id, Media *result);
int findMemberById(int id, Member *result);
void saveMedia(const Media *item);
void saveMember(const Member *item);
void saveLoan(const Loan *item);
void updateMediaRecord(const Media *item);
void updateLoanRecord(const Loan *item);
void todayString(char *buffer, size_t size);
void addDaysString(char *buffer, size_t size, int days);

void exportRecords(void);
int saved = 0;
int main(int argc, char **argv) {
    int choice;
    createDataDirectory();
    // One request per process. Use the same functions as the console.
    if (argc == 2) {
        const char *action = argv[1];
        if (!strcmp(action,"list")) { exportRecords(); return 0; }
        if (!strcmp(action,"add")) addMedia();
        else if (!strcmp(action,"edit")) editMedia();
        else if (!strcmp(action,"remove")) deactivateMedia();
        else if (!strcmp(action,"member")) addMember();
        else if (!strcmp(action,"checkout")) checkoutMedia();
        else if (!strcmp(action,"close")) returnMedia();
        return saved ? 0 : 1;
    }

    do {
        printf("\n==============================================\n");
        printf("       LIBRANOVA - MULTI-MEDIA LIBRARY\n");
        printf("==============================================\n");
        printf("  1. Dashboard\n");
        printf("  2. Add media item\n");
        printf("  3. View all media\n");
        printf("  4. Search media\n");
        printf("  5. Edit media details\n");
        printf("  6. Deactivate media item\n");
        printf("  7. Register member\n");
        printf("  8. View members\n");
        printf("  9. Checkout / digital access\n");
        printf(" 10. Close loan or digital access\n");
        printf(" 11. View transactions\n");
        printf(" 12. Reports\n");
        printf("  0. Exit\n");
        printf("----------------------------------------------\n");
        choice = readInt("Choose an option: ", 0, 12);

        switch (choice) {
            case 1: showDashboard(); pauseScreen(); break;
            case 2: addMedia(); pauseScreen(); break;
            case 3: listMedia(); pauseScreen(); break;
            case 4: searchMedia(); pauseScreen(); break;
            case 5: editMedia(); pauseScreen(); break;
            case 6: deactivateMedia(); pauseScreen(); break;
            case 7: addMember(); pauseScreen(); break;
            case 8: listMembers(); pauseScreen(); break;
            case 9: checkoutMedia(); pauseScreen(); break;
            case 10: returnMedia(); pauseScreen(); break;
            case 11: listTransactions(); pauseScreen(); break;
            case 12: showReports(); pauseScreen(); break;
            case 0: printf("\nThank you for using LibraNova!\n"); break;
        }
    } while (choice != 0);

    return 0;
}

void createDataDirectory(void) {
#ifdef _WIN32
    int result = _mkdir(DATA_DIR);
#else
    int result = mkdir(DATA_DIR, 0700);
#endif
    if (result && errno != EEXIST) { perror("data"); exit(2); }
}

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

void readLine(const char *prompt, char *buffer, int size) {
    char line[512];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) exit(1);
        if (!strchr(line,'\n') && !feof(stdin)) clearInput();
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] && strlen(line) < (size_t)size && !strchr(line,'\t')) {
            strcpy(buffer,line);
            return;
        }
        fprintf(stderr,"Enter 1 to %d bytes without tabs.\n",size-1);
    }
}

int readInt(const char *prompt, int min, int max) {
    char line[80];
    char *end;
    long value;
    while (1) {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        if (end != line && *end == '\0' && value >= min && value <= max)
            return (int)value;
        printf("Please enter a whole number from %d to %d.\n", min, max);
    }
}

void copyText(char *dest, const char *src, size_t size) {
    if (size == 0) return;
    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';
}

int nextId(const char *filename, size_t recordSize) {
    FILE *fp = fopen(filename, "rb");
    long count = 0;
    if (fp != NULL) {
        fseek(fp, 0, SEEK_END);
        count = ftell(fp) / (long)recordSize;
        fclose(fp);
    }
    return (int)count + 1;
}

void saveMedia(const Media *item) {
    FILE *fp = fopen(MEDIA_FILE, "ab");
    if (!fp) { perror("Open"); exit(2); }
    if (fwrite(item, sizeof(Media), 1, fp) != 1) exit(2);
    if (fclose(fp)) exit(2);
    saved = 1;
}

void saveMember(const Member *item) {
    FILE *fp = fopen(MEMBER_FILE, "ab");
    if (!fp) { perror("Open"); exit(2); }
    if (fwrite(item, sizeof(Member), 1, fp) != 1) exit(2);
    if (fclose(fp)) exit(2);
    saved = 1;
}

void saveLoan(const Loan *item) {
    FILE *fp = fopen(LOAN_FILE, "ab");
    if (!fp) { perror("Open"); exit(2); }
    if (fwrite(item, sizeof(Loan), 1, fp) != 1) exit(2);
    if (fclose(fp)) exit(2);
    saved = 1;
}

int findMediaById(int id, Media *result) {
    FILE *fp = fopen(MEDIA_FILE, "rb");
    Media item;
    if (!fp) return 0;
    while (fread(&item, sizeof(Media), 1, fp) == 1) {
        if (item.id == id && item.active) {
            *result = item;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int findMemberById(int id, Member *result) {
    FILE *fp = fopen(MEMBER_FILE, "rb");
    Member item;
    if (!fp) return 0;
    while (fread(&item, sizeof(Member), 1, fp) == 1) {
        if (item.id == id && item.active) {
            *result = item;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void updateMediaRecord(const Media *item) {
    FILE *fp = fopen(MEDIA_FILE, "rb+");
    Media current;
    if (!fp) { perror("Open"); exit(2); }
    while (fread(&current, sizeof(Media), 1, fp) == 1) {
        if (current.id == item->id) {
            if (fseek(fp, -(long)sizeof(Media), SEEK_CUR)) exit(2);
            if (fwrite(item, sizeof(Media), 1, fp) != 1) exit(2);
            if (fclose(fp)) exit(2);
            saved = 1;
            return;
        }
    }
    fclose(fp);
    exit(2);
}

void updateLoanRecord(const Loan *item) {
    FILE *fp = fopen(LOAN_FILE, "rb+");
    Loan current;
    if (!fp) { perror("Open"); exit(2); }
    while (fread(&current, sizeof(Loan), 1, fp) == 1) {
        if (current.id == item->id) {
            if (fseek(fp, -(long)sizeof(Loan), SEEK_CUR)) exit(2);
            if (fwrite(item, sizeof(Loan), 1, fp) != 1) exit(2);
            if (fclose(fp)) exit(2);
            saved = 1;
            return;
        }
    }
    fclose(fp);
    exit(2);
}

void addMedia(void) {
    Media item;
    int type;
    memset(&item, 0, sizeof(item));
    item.id = nextId(MEDIA_FILE, sizeof(Media));
    item.active = 1;

    printf("\n--- ADD MEDIA ITEM ---\n");
    readLine("Title: ", item.title, sizeof(item.title));
    readLine("Creator (author/director/artist/developer): ", item.creator, sizeof(item.creator));
    readLine("Category (e.g. Books, Movies, Songs, Games, or your own): ", item.category, sizeof(item.category));
    readLine("Format (paperback, DVD, MP3, PDF, etc.): ", item.format, sizeof(item.format));
    readLine("Platform (PC, PlayStation, web, N/A): ", item.platform, sizeof(item.platform));
    item.releaseYear = readInt("Release/publication year (1000-2100): ", 1000, 2100);
    type = readInt("Media type: 1 Physical, 2 Digital: ", 1, 2);
    item.isDigital = (type == 2);
    item.totalCopies = readInt("Number of copies/licences: ", 1, 100000);
    item.availableCopies = item.totalCopies;

    saveMedia(&item);
    printf("\nMedia item saved. Assigned ID: %d\n", item.id);
}

void printMedia(const Media *m) {
    printf("\nID: %d | %s | %s\n", m->id, m->title, m->category);
    printf("Creator: %s | Year: %d | %s\n", m->creator, m->releaseYear,
           m->isDigital ? "DIGITAL" : "PHYSICAL");
    printf("Format: %s | Platform: %s\n", m->format, m->platform);
    printf("Copies/licences: %d total, %d available\n", m->totalCopies, m->availableCopies);
}

void listMedia(void) {
    FILE *fp = fopen(MEDIA_FILE, "rb");
    Media item;
    int found = 0;
    printf("\n--- MEDIA CATALOGUE ---\n");
    if (!fp) { printf("No media records yet.\n"); return; }
    while (fread(&item, sizeof(Media), 1, fp) == 1) {
        if (item.active) { printMedia(&item); found = 1; }
    }
    if (!found) printf("No active media records.\n");
    fclose(fp);
}

void searchMedia(void) {
    FILE *fp = fopen(MEDIA_FILE, "rb");
    Media item;
    char keyword[TITLE_LEN];
    int found = 0;
    if (!fp) { printf("No media records yet.\n"); return; }
    readLine("Search title, creator, or category: ", keyword, sizeof(keyword));
    printf("\n--- SEARCH RESULTS ---\n");
    while (fread(&item, sizeof(Media), 1, fp) == 1) {
        if (item.active &&
            (strstr(item.title, keyword) || strstr(item.creator, keyword) ||
             strstr(item.category, keyword))) {
            printMedia(&item);
            found = 1;
        }
    }
    if (!found) printf("No matching items found.\n");
    fclose(fp);
}

void editMedia(void) {
    int id;
    Media item;
    printf("\n--- EDIT MEDIA ---\n");
    id = readInt("Media ID: ", 1, 100000000);
    if (!findMediaById(id, &item)) { printf("Active media ID not found.\n"); return; }
    printf("Editing: %s\n", item.title);
    readLine("New title: ", item.title, sizeof(item.title));
    readLine("New creator: ", item.creator, sizeof(item.creator));
    readLine("New category: ", item.category, sizeof(item.category));
    readLine("New format: ", item.format, sizeof(item.format));
    readLine("New platform: ", item.platform, sizeof(item.platform));
    item.releaseYear = readInt("New year (1000-2100): ", 1000, 2100);
    int borrowed = item.totalCopies - item.availableCopies;
    item.totalCopies = readInt("New total copies/licences: ", 1, 100000);
    if (item.totalCopies < borrowed) {
        puts("Too few copies for open transactions."); return;
    }
    item.availableCopies = item.totalCopies - borrowed;
    updateMediaRecord(&item);
    printf("Media details updated.\n");
}

void deactivateMedia(void) {
    int id;
    Media item;
    printf("\n--- DEACTIVATE MEDIA ---\n");
    id = readInt("Media ID: ", 1, 100000000);
    if (!findMediaById(id, &item)) { printf("Active media ID not found.\n"); return; }
    if (item.availableCopies != item.totalCopies) {
        printf("Cannot deactivate: some copies/licences are currently checked out.\n");
        return;
    }
    item.active = 0;
    updateMediaRecord(&item);
    printf("Media item deactivated (record retained in file).\n");
}

void addMember(void) {
    Member member;
    memset(&member, 0, sizeof(member));
    member.id = nextId(MEMBER_FILE, sizeof(Member));
    member.active = 1;
    printf("\n--- REGISTER MEMBER ---\n");
    readLine("Full name: ", member.name, sizeof(member.name));
    readLine("Email: ", member.email, sizeof(member.email));
    saveMember(&member);
    printf("Member registered. Assigned ID: %d\n", member.id);
}

void listMembers(void) {
    FILE *fp = fopen(MEMBER_FILE, "rb");
    Member member;
    int found = 0;
    printf("\n--- MEMBERS ---\n");
    if (!fp) { printf("No members registered yet.\n"); return; }
    while (fread(&member, sizeof(Member), 1, fp) == 1) {
        if (member.active) {
            printf("ID: %d | Name: %s | Email: %s\n", member.id, member.name, member.email);
            found = 1;
        }
    }
    if (!found) printf("No active members.\n");
    fclose(fp);
}

void todayString(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tmInfo = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d", tmInfo);
}

void addDaysString(char *buffer, size_t size, int days) {
    time_t now = time(NULL) + (time_t)days * 24 * 60 * 60;
    struct tm *tmInfo = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d", tmInfo);
}

void checkoutMedia(void) {
    int mediaId, memberId, days, mode;
    Media media;
    Member member;
    Loan loan;
    printf("\n--- CHECKOUT / DIGITAL ACCESS ---\n");
    mediaId = readInt("Media ID: ", 1, 100000000);
    if (!findMediaById(mediaId, &media)) { printf("Media item not found.\n"); return; }
    memberId = readInt("Member ID: ", 1, 100000000);
    if (!findMemberById(memberId, &member)) { printf("Member not found.\n"); return; }
    if (media.availableCopies < 1) { printf("No copies/licences currently available.\n"); return; }

    mode = readInt("Transaction: 1 Physical loan, 2 Digital access: ", 1, 2);
    if (mode == 1 && media.isDigital) {
        printf("This record is marked digital. Choose digital access instead.\n"); return;
    }
    if (mode == 2 && !media.isDigital) {
        printf("This record is marked physical. Choose physical loan instead.\n"); return;
    }

    days = readInt("Access/loan duration in days (1-365): ", 1, 365);
    memset(&loan, 0, sizeof(loan));
    loan.id = nextId(LOAN_FILE, sizeof(Loan));
    loan.mediaId = mediaId;
    loan.memberId = memberId;
    loan.isDigitalAccess = (mode == 2);
    loan.active = 1;
    todayString(loan.startDate, sizeof(loan.startDate));
    addDaysString(loan.dueDate, sizeof(loan.dueDate), days);
    loan.returned = 0;
    media.availableCopies--;
    updateMediaRecord(&media);
    saveLoan(&loan);
    printf("Transaction created. Reference ID: %d | Due/expiry date: %s\n", loan.id, loan.dueDate);
}

void returnMedia(void) {
    int loanId;
    FILE *fp = fopen(LOAN_FILE, "rb");
    Loan loan;
    Media media;
    if (!fp) { printf("No transactions found.\n"); return; }
    printf("\n--- CLOSE TRANSACTION ---\n");
    loanId = readInt("Transaction ID: ", 1, 100000000);
    while (fread(&loan, sizeof(Loan), 1, fp) == 1) {
        if (loan.id == loanId && loan.active && !loan.returned) {
            fclose(fp);
            if (findMediaById(loan.mediaId, &media)) {
                media.availableCopies++;
                if (media.availableCopies > media.totalCopies) media.availableCopies = media.totalCopies;
                updateMediaRecord(&media);
            }
            loan.returned = 1;
            updateLoanRecord(&loan);
            printf("Transaction closed.\n");
            return;
        }
    }
    fclose(fp);
    printf("Open transaction not found.\n");
}

void listTransactions(void) {
    FILE *fp = fopen(LOAN_FILE, "rb");
    Loan loan;
    if (!fp) { printf("No transactions yet.\n"); return; }
    printf("\n--- TRANSACTIONS ---\n");
    while (fread(&loan, sizeof(Loan), 1, fp) == 1) {
        if (loan.active) {
            printf("Transaction %d | Media ID %d | Member ID %d | %s | %s | Due %s | %s\n",
                   loan.id, loan.mediaId, loan.memberId,
                   loan.isDigitalAccess ? "DIGITAL ACCESS" : "PHYSICAL LOAN",
                   loan.startDate, loan.dueDate,
                   loan.returned ? "CLOSED" : "OPEN");
        }
    }
    fclose(fp);
}

void showDashboard(void) {
    FILE *fp;
    Media media;
    Member member;
    Loan loan;
    int total = 0, physical = 0, digital = 0, available = 0, members = 0, openLoans = 0;
    fp = fopen(MEDIA_FILE, "rb");
    if (fp) {
        while (fread(&media, sizeof(Media), 1, fp) == 1) {
            if (media.active) {
                total++;
                available += media.availableCopies;
                if (media.isDigital) digital++; else physical++;
            }
        }
        fclose(fp);
    }
    fp = fopen(MEMBER_FILE, "rb");
    if (fp) {
        while (fread(&member, sizeof(Member), 1, fp) == 1)
            if (member.active) members++;
        fclose(fp);
    }
    fp = fopen(LOAN_FILE, "rb");
    if (fp) {
        while (fread(&loan, sizeof(Loan), 1, fp) == 1)
            if (loan.active && !loan.returned) openLoans++;
        fclose(fp);
    }
    printf("\n========== LIBRANOVA DASHBOARD ==========\n");
    printf("Media titles/records : %d\n", total);
    printf("Physical records     : %d\n", physical);
    printf("Digital records      : %d\n", digital);
    printf("Available copies     : %d\n", available);
    printf("Registered members   : %d\n", members);
    printf("Open transactions    : %d\n", openLoans);
    printf("=========================================\n");
}

void showReports(void) {
    FILE *fp = fopen(MEDIA_FILE, "rb");
    Media media;
    int physical = 0, digital = 0, copies = 0, titles = 0;
    if (fp) {
        while (fread(&media, sizeof(Media), 1, fp) == 1) {
            if (media.active) {
                titles++;
                copies += media.totalCopies;
                if (media.isDigital) digital++; else physical++;
            }
        }
        fclose(fp);
    }
    printf("\n--- INVENTORY REPORT ---\n");
    printf("Active media records: %d\n", titles);
    printf("Physical records: %d\n", physical);
    printf("Digital records: %d\n", digital);
    printf("Total copies/licences: %d\n", copies);
    printf("\nNote: custom categories are stored in the same category field.\n");
}

void pauseScreen(void) {
    char line[8];
    printf("\nPress ENTER to continue...");
    fgets(line, sizeof(line), stdin);
}

// Tab-separated rows for the local web server. Input fields exclude tabs.
void exportRecords(void) {
    Media m;
    Member u;
    Loan l;
    FILE *fp = fopen(MEDIA_FILE,"rb");
    if (fp) {
        while (fread(&m,sizeof m,1,fp))
            if (m.active)
                printf("M\t%d\t%s\t%s\t%s\t%s\t%s\t%d\t%s\t%d\t%d\n",
                       m.id,m.title,m.creator,m.category,m.format,m.platform,
                       m.releaseYear,m.isDigital?"Digital":"Physical",m.totalCopies,m.availableCopies);
        fclose(fp);
    }
    fp = fopen(MEMBER_FILE,"rb");
    if (fp) {
        while (fread(&u,sizeof u,1,fp))
            if (u.active) printf("U\t%d\t%s\t%s\n",u.id,u.name,u.email);
        fclose(fp);
    }
    fp = fopen(LOAN_FILE,"rb");
    if (fp) {
        while (fread(&l,sizeof l,1,fp))
            if (l.active) printf("L\t%d\t%d\t%d\t%s\t%s\t%d\n",l.id,l.mediaId,
                l.memberId,l.isDigitalAccess?"Digital access":"Physical loan",l.dueDate,l.returned);
        fclose(fp);
    }
}
