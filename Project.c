#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE   101     
#define NAME_LEN     50
#define PHONE_LEN    20
#define EMAIL_LEN    60
#define GROUP_LEN    20
#define MODEL_LEN    50
#define BRAND_LEN    30
#define COLOR_LEN    30
#define STORAGE_LEN  10

typedef struct PhoneInfo {
    char model[MODEL_LEN];
    char brand[BRAND_LEN];
    char storage[STORAGE_LEN];
    char color[COLOR_LEN];
} PhoneInfo;

typedef struct Contact {
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
    char group[GROUP_LEN];
    PhoneInfo favPhone;
    struct Contact *next;   
} Contact;

/* Hash Table */
typedef struct HashTable {
    Contact *buckets[TABLE_SIZE];
    int size;
} HashTable;

int hashFunction(const char *key) {
    unsigned long hash = 0;
    while (*key) {
        hash = (hash * 31 + (unsigned char)(*key)) % TABLE_SIZE;
        key++;
    }
    return (int)hash;
}

void initHashTable(HashTable *ht) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++)
        ht->buckets[i] = NULL;
    ht->size = 0;
}

Contact *createContact(const char *name, const char *phone,
                       const char *email, const char *group,
                       const char *model, const char *brand,
                       const char *storage, const char *color) {
    Contact *c = (Contact *)malloc(sizeof(Contact));
    if (!c) { printf("Memory allocation failed!\n"); exit(1); }
    strncpy(c->name,           name,    NAME_LEN - 1);
    strncpy(c->phone,          phone,   PHONE_LEN - 1);
    strncpy(c->email,          email,   EMAIL_LEN - 1);
    strncpy(c->group,          group,   GROUP_LEN - 1);
    strncpy(c->favPhone.model,   model,   MODEL_LEN - 1);
    strncpy(c->favPhone.brand,   brand,   BRAND_LEN - 1);
    strncpy(c->favPhone.storage, storage, STORAGE_LEN - 1);
    strncpy(c->favPhone.color,   color,   COLOR_LEN - 1);
    c->name[NAME_LEN-1]           = '\0';
    c->phone[PHONE_LEN-1]         = '\0';
    c->email[EMAIL_LEN-1]         = '\0';
    c->group[GROUP_LEN-1]         = '\0';
    c->favPhone.model[MODEL_LEN-1]     = '\0';
    c->favPhone.brand[BRAND_LEN-1]     = '\0';
    c->favPhone.storage[STORAGE_LEN-1] = '\0';
    c->favPhone.color[COLOR_LEN-1]     = '\0';
    c->next = NULL;
    return c;
}

void insertContact(HashTable *ht, const char *name, const char *phone,
                   const char *email, const char *group,
                   const char *model, const char *brand,
                   const char *storage, const char *color) {
    int idx = hashFunction(phone);
   
    Contact *cur = ht->buckets[idx];
    while (cur) {
        if (strcmp(cur->phone, phone) == 0) {
            printf("\n  [!] Contact with this phone number already exists!\n");
            return;
        }
        cur = cur->next;
    }
    Contact *newContact = createContact(name, phone, email, group,
                                        model, brand, storage, color);
    
    newContact->next   = ht->buckets[idx];
    ht->buckets[idx]   = newContact;
    ht->size++;
    printf("\n  [+] Contact '%s' added successfully!\n", name);
}

Contact *searchByPhone(HashTable *ht, const char *phone) {
    int idx = hashFunction(phone);
    Contact *cur = ht->buckets[idx];
    while (cur) {
        if (strcmp(cur->phone, phone) == 0)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

void searchByName(HashTable *ht, const char *name) {
    int found = 0, i;
    printf("\n  Search results for \"%s\":\n", name);
    printf("  %-25s %-18s %-30s\n", "Name", "Phone", "Email");
    printf("  %s\n", "-----------------------------------------------------------------------");
    for (i = 0; i < TABLE_SIZE; i++) {
        Contact *cur = ht->buckets[i];
        while (cur) {
            
            char haystack[NAME_LEN], needle[NAME_LEN];
            int j;
            strncpy(haystack, cur->name, NAME_LEN-1);
            strncpy(needle,   name,      NAME_LEN-1);
            for (j = 0; haystack[j]; j++) haystack[j] = tolower(haystack[j]);
            for (j = 0; needle[j];   j++) needle[j]   = tolower(needle[j]);
            if (strstr(haystack, needle)) {
                printf("  %-25s %-18s %-30s\n", cur->name, cur->phone, cur->email);
                found++;
            }
            cur = cur->next;
        }
    }
    if (!found) printf("  No contacts found.\n");
    else printf("\n  Total found: %d\n", found);
}

void deleteContact(HashTable *ht, const char *phone) {
    int idx = hashFunction(phone);
    Contact *cur  = ht->buckets[idx];
    Contact *prev = NULL;
    while (cur) {
        if (strcmp(cur->phone, phone) == 0) {
            if (prev) prev->next        = cur->next;
            else      ht->buckets[idx]  = cur->next;
            printf("\n  [-] Contact '%s' deleted.\n", cur->name);
            free(cur);
            ht->size--;
            return;
        }
        prev = cur;
        cur  = cur->next;
    }
    printf("\n  [!] Contact not found.\n");
}

void displayContact(Contact *c) {
    printf("\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |              CONTACT DETAILS                     |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |  Name    : %-37s|\n", c->name);
    printf("  |  Phone   : %-37s|\n", c->phone);
    printf("  |  Email   : %-37s|\n", c->email);
    printf("  |  Group   : %-37s|\n", c->group);
    printf("  +--------------------------------------------------+\n");
    printf("  |         FAVORITE CELL PHONE INFO                 |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |  Model   : %-37s|\n", c->favPhone.model);
    printf("  |  Brand   : %-37s|\n", c->favPhone.brand);
    printf("  |  Storage : %-37s|\n", c->favPhone.storage);
    printf("  |  Color   : %-37s|\n", c->favPhone.color);
    printf("  +--------------------------------------------------+\n");
}

int collectAll(HashTable *ht, Contact **arr, int maxSize) {
    int count = 0, i;
    for (i = 0; i < TABLE_SIZE && count < maxSize; i++) {
        Contact *cur = ht->buckets[i];
        while (cur && count < maxSize) {
            arr[count++] = cur;
            cur = cur->next;
        }
    }
    return count;
}

int cmpContact(const void *a, const void *b) {
    return strcmp((*(Contact **)a)->name, (*(Contact **)b)->name);
}

void displayAll(HashTable *ht) {
    if (ht->size == 0) {
        printf("\n  Phone book is empty.\n");
        return;
    }
    Contact **arr = (Contact **)malloc(ht->size * sizeof(Contact *));
    if (!arr) { printf("Memory error.\n"); return; }
    int count = collectAll(ht, arr, ht->size);
    qsort(arr, count, sizeof(Contact *), cmpContact);

    printf("\n  %-4s %-25s %-18s %-20s %-25s\n",
           "No.", "Name", "Phone", "Group", "Fav Phone");
    printf("  %s\n",
           "-------------------------------------------------------------------------------------");
    int i;
    for (i = 0; i < count; i++) {
        printf("  %-4d %-25s %-18s %-20s %-25s\n",
               i + 1,
               arr[i]->name,
               arr[i]->phone,
               arr[i]->group,
               arr[i]->favPhone.model);
    }
    printf("\n  Total contacts: %d\n", count);
    free(arr);
}

void readString(const char *prompt, char *buf, int size) {
    printf("  %s", prompt);
    fflush(stdout);
    if (fgets(buf, size, stdin)) {
        buf[strcspn(buf, "\n")] = '\0';
    }
}

void loadSampleData(HashTable *ht) {
    insertContact(ht, "Ahmed Hassan",    "+880 1711 123456",
                  "ahmed@gmail.com",    "Friends",
                  "Samsung Galaxy S24", "Samsung", "256GB", "Phantom Black");
    insertContact(ht, "Fatima Rahman",   "+880 1812 654321",
                  "fatima@yahoo.com",   "Family",
                  "iPhone 15 Pro",      "Apple",   "512GB", "Natural Titanium");
    insertContact(ht, "Rafi Islam",      "+880 1933 987654",
                  "rafi@outlook.com",   "University",
                  "Google Pixel 8",     "Google",  "128GB", "Hazel");
    insertContact(ht, "Nadia Chowdhury", "+880 1677 246810",
                  "nadia@gmail.com",    "Work",
                  "OnePlus 12",         "OnePlus", "256GB", "Silky Black");
    insertContact(ht, "Tariq Hossain",   "+880 1799 135791",
                  "tariq@gmail.com",    "Friends",
                  "Xiaomi 14 Ultra",    "Xiaomi",  "512GB", "White");
}

void printBanner() {
    printf("\n");
    printf("  ╔══════════════════════════════════════════════╗\n");
    printf("  ║         PHONE BOOK — DATA STRUCTURES         ║\n");
    printf("  ║      Hash Table + Linked List (Chaining)     ║\n");
    printf("  ╚══════════════════════════════════════════════╝\n");
}

void printMenu() {
    printf("\n");
    printf("  ┌─────────────────────────────────┐\n");
    printf("  │            MAIN MENU            │\n");
    printf("  ├─────────────────────────────────┤\n");
    printf("  │  1. Add New Contact             │\n");
    printf("  │  2. Search by Phone Number      │\n");
    printf("  │  3. Search by Name              │\n");
    printf("  │  4. Display All Contacts        │\n");
    printf("  │  5. Delete Contact              │\n");
    printf("  │  6. View Phone Book Statistics  │\n");
    printf("  │  0. Exit                        │\n");
    printf("  └─────────────────────────────────┘\n");
    printf("  Enter choice: ");
}

void showStats(HashTable *ht) {
    int used = 0, maxChain = 0, i;
    for (i = 0; i < TABLE_SIZE; i++) {
        if (ht->buckets[i]) {
            used++;
            int len = 0;
            Contact *cur = ht->buckets[i];
            while (cur) { len++; cur = cur->next; }
            if (len > maxChain) maxChain = len;
        }
    }
    printf("\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |           HASH TABLE STATISTICS                  |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |  Table size      : %-29d|\n", TABLE_SIZE);
    printf("  |  Total contacts  : %-29d|\n", ht->size);
    printf("  |  Buckets used    : %-29d|\n", used);
    printf("  |  Load factor     : %-28.2f%%|\n",
           (double)ht->size / TABLE_SIZE * 100.0);
    printf("  |  Max chain length: %-29d|\n", maxChain);
    printf("  +--------------------------------------------------+\n");
    printf("  |  Hash Function: h = (h*31 + char) mod %d       |\n", TABLE_SIZE);
    printf("  |  Collision: Chaining (Linked List per bucket)   |\n");
    printf("  |  Insert/Search/Delete: O(1) avg, O(n) worst     |\n");
    printf("  +--------------------------------------------------+\n");
}

void freeHashTable(HashTable *ht) {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        Contact *cur = ht->buckets[i];
        while (cur) {
            Contact *tmp = cur;
            cur = cur->next;
            free(tmp);
        }
        ht->buckets[i] = NULL;
    }
    ht->size = 0;
}

int main() {
    HashTable ht;
    initHashTable(&ht);
    loadSampleData(&ht);

    printBanner();
    printf("\n  [*] 5 sample contacts loaded.\n");

    int choice;
    char phone[PHONE_LEN], name[NAME_LEN];
    char email[EMAIL_LEN], group[GROUP_LEN];
    char model[MODEL_LEN], brand[BRAND_LEN];
    char storage[STORAGE_LEN], color[COLOR_LEN];

    do {
        printMenu();
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {

            case 1: 
                printf("\n  ── Add New Contact ──────────────────────\n");
                readString("Full Name    : ", name,    NAME_LEN);
                readString("Phone Number : ", phone,   PHONE_LEN);
                readString("Email        : ", email,   EMAIL_LEN);
                readString("Group        : ", group,   GROUP_LEN);
                printf("\n  ── Favorite Cell Phone ──────────────────\n");
                readString("Phone Model  : ", model,   MODEL_LEN);
                readString("Brand        : ", brand,   BRAND_LEN);
                readString("Storage      : ", storage, STORAGE_LEN);
                readString("Color        : ", color,   COLOR_LEN);
                insertContact(&ht, name, phone, email, group,
                              model, brand, storage, color);
                break;

            case 2: 
                printf("\n  ── Search by Phone Number ───────────────\n");
                readString("Enter phone  : ", phone, PHONE_LEN);
                {
                    Contact *found = searchByPhone(&ht, phone);
                    if (found) displayContact(found);
                    else printf("\n  [!] No contact found with that number.\n");
                }
                break;

            case 3: 
                printf("\n  ── Search by Name ───────────────────────\n");
                readString("Enter name   : ", name, NAME_LEN);
                searchByName(&ht, name);
                break;

            case 4:
                printf("\n  ── All Contacts (A-Z) ───────────────────\n");
                displayAll(&ht);
                break;

            case 5: 
                printf("\n  ── Delete Contact ───────────────────────\n");
                readString("Enter phone  : ", phone, PHONE_LEN);
                deleteContact(&ht, phone);
                break;

            case 6: 
                showStats(&ht);
                break;

            case 0:
                printf("\n  Goodbye! Freeing memory...\n");
                freeHashTable(&ht);
                printf("  Memory freed. Program ended.\n\n");
                break;

            default:
                printf("\n  [!] Invalid choice. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}


