#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// structure of each transaction
struct Transaction {
  int id;
  char type[10];
  float amount;
  char category[20];
  char date[12];
};

// func definations
void addTransaction();
void viewTransactions();
void editTransaction();
void deleteTransaction();
void monthlyReport();
void menu();
void saveTransaction(struct Transaction t);
int loadTransactions(struct Transaction arr[]);
void saveAll(struct Transaction arr[], int count);

int main() {
  menu();
  return 0;
}

// menu
void menu() {
  int choice;
  while (1) {
     printf("\n=============== MY WALLET PRO ===============\n");
     printf("1. Add Transaction (Income/Expense)\n");
     printf("2. View All Transactions\n");
     printf("3. Edit a Transaction\n");
     printf("4. Delete a Transaction\n");
     printf("5. Monthly Report\n");
     printf("6. Exit\n");
     printf("Enter choice: ");
     scanf("%d", &choice);

     switch (choice) {
       case 1: addTransaction(); break;
       case 2: viewTransactions(); break;
       case 3: editTransaction(); break;
       case 4: deleteTransaction(); break;
       case 5: monthlyReport(); break;
       case 6: printf("Exiting program... \n"); return;
       default: printf("Invalid choice! Try again.\n");
    }
  }
}

// function declarations:
void addTransaction() {
  struct Transaction t;
  FILE *fp = fopen("all-transactions.txt", "a");

  if(!fp) {
    printf("Error opening file: \n");
    return;
  }

  struct Transaction arr[500];
  int count = loadTransactions(arr);
  t.id = count + 1;

  printf("Enter type (Income/Expense): ");
  scanf("%s", t.type);


  printf("Enter amount: ");
  scanf("%f", &t.amount);


  printf("Enter category: ");
  scanf("%s", t.category);


  printf("Enter date (YYYY-MM-DD): ");
  scanf("%s", t.date);

  fprintf(fp, "%d,%s,%.2f,%s,%s\n", 
        t.id, t.type, t.amount, t.category, t.date);
  fclose(fp);

  printf("Transaction added successfully");
}

void viewTransactions() {
  struct Transaction arr[500];
  int count = loadTransactions(arr);

  if (count == 0) {
    printf("No transactions found! \n");
    return;
  }

  printf("\nID Type Amount Category Date\n");
  printf("-----------------------------------------------\n");


  for (int i = 0; i < count; i++) {
    printf("%d %-8s %.2f %-12s %s\n",
    arr[i].id, arr[i].type, arr[i].amount, arr[i].category, arr[i].date);
  }
}

void editTransaction() {
  int id;
  printf("Enter Transaction ID to edit: ");
  scanf("%d", &id);

  struct Transaction arr[500];
  int count = loadTransactions(arr);
  int found = 0;

  for (int i = 0; i < count; i++) {
    if (arr[i].id == id) {
      found = 1;
      printf("Editing Transaction ID %d\n", id);
      printf("Enter new type: "); scanf("%s", arr[i].type);
      printf("Enter new amount: "); scanf("%f", &arr[i].amount);
      printf("Enter new category: "); scanf("%s", arr[i].category);
      printf("Enter new date: "); scanf("%s", arr[i].date);
      break;
    } 
  }


  if (!found) {
    printf("Transaction not found!\n");
    return;
  }
  saveAll(arr, count);
  printf("Transaction updated!\n");
}

void deleteTransaction() {
  int id;
  printf("Enter Transaction ID to delete: ");
  scanf("%d", &id);

  struct Transaction arr[500];
  int count = loadTransactions(arr);
  int found = 0;
  int newCount = 0;
  struct Transaction newArr[500];

  for (int i = 0; i < count; i++) {
    if (arr[i].id == id) {
      found = 1;
      continue;
    }
    newArr[newCount++] = arr[i];
  }

  if (!found) {
    printf("Transaction not found!\n");
    return;
  }

  saveAll(newArr, newCount);
  printf("Transaction deleted!\n");
}

void monthlyReport() {
  char month[3];
  char year[5];

  printf("Enter month (MM): ");
  scanf("%s", month);
  printf("Enter year (YYYY): ");
  scanf("%s", year);


  char target[10];
  sprintf(target, "%s-%s", year, month);

  struct Transaction arr[500];
  int count = loadTransactions(arr);

  float income = 0, expense = 0;

  for (int i = 0; i < count; i++) {
    if (strstr(arr[i].date, target)) {
    if (strcmp(arr[i].type, "Income") == 0)
      income += arr[i].amount;
    else
      expense += arr[i].amount;
    }
  }

  printf("\nMonthly Report for %s-%s\n", month, year);
  printf("Income: %.2f\n", income);
  printf("Expense: %.2f\n", expense);
  printf("Net: %.2f\n", income - expense);
}

int loadTransactions(struct Transaction arr[]) {
  FILE *fp = fopen("all-transactions.txt", "r");
  if (!fp) return 0;

  int count = 0;
  while (!feof(fp)) {
    fscanf(fp, "%d,%[^,],%f,%[^,],%s\n",
      &arr[count].id,
      arr[count].type,
      &arr[count].amount,
      arr[count].category,
      arr[count].date);
    count++;
  }
  fclose(fp);
  return count - 1;
}

void saveAll(struct Transaction arr[], int count) {
  FILE *fp = fopen("all-transactions.txt", "w");
  for (int i = 0; i < count; i++) {
    fprintf(fp, "%d,%s,%.2f,%s,%s\n",
    arr[i].id, arr[i].type, arr[i].amount,
    arr[i].category, arr[i].date);
  }
  fclose(fp);
}