#include<iostream>
#include<ctime>
#include <iomanip>
#include<fstream>
#include<string>
using namespace std;


const int MAX_ACCOUNTS = 3;
const int MAX_USERS = 10;
const int MAX_TRANSACTIONS = 100;
const int NUM_CATEGORIES = 6;

struct Transaction{
    int transactionID;
    string transaction_Date;
    int transaction_Amount;
    string transaction_Type;
    string transaction_Account;
    string transaction_Category;
    string transaction_Description;
    int transaction_UserID;
};
const string categoryNames[NUM_CATEGORIES] = {"Food", "Transportation", "Entertainment", "Utilities", "Rent", "Others"};
string monthNames [12] = {
                "Jan", "Feb", "Mar", "Apr", "May", "Jun",
                "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
            };
struct Budget{
    double totalMonthlyLimit = 0;
    double Category_Limit[NUM_CATEGORIES] = {};
    int warningPercent = 0;
    double highSpendingAmount = 0;

};

struct User {
    int userID;
    string name;
    int accountCount = 0;
    string accountNames[MAX_ACCOUNTS];
    Budget userBudget;
};
void loadDemoData(User users[], int &userCount,
                  Transaction transactions[], int &transactionCount) {

    cout << "===== Loading Demo Data =====\n";

    // Check whether there is enough space
    if(transactionCount + 30 > MAX_TRANSACTIONS) {
        cout << "Not enough space to load demo data.\n";
        return;
    }

    // Avoid loading the same demo data repeatedly
    if(transactionCount > 0) {
        cout << "Transactions already exist. Demo data was not loaded.\n";
        return;
    }

    // Create a demo user if no user exists
    if(userCount == 0) {

        users[userCount].userID = 6 + userCount;
        users[userCount].name = "Demo User";

        users[userCount].accountNames[0] = "Cash";
        users[userCount].accountNames[1] = "Bank";
        users[userCount].accountCount = 2;

        userCount++;
    }

    // Use the first registered user
    int demoUserID = users[0].userID;

    // Use the first account belonging to that user
    string demoAccount = users[0].accountNames[0];

    Transaction demoData[30] = {

        // JANUARY
        {1001, "2026-01-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1002, "2026-01-08", 4500, "Expense", "", "Food", "Grocery shopping", 0},
        {1003, "2026-01-15", 2000, "Expense", "", "Transportation", "Fuel", 0},

        // FEBRUARY
        {1004, "2026-02-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1005, "2026-02-12", 6000, "Expense", "", "Utilities", "Electricity bill", 0},

        // MARCH
        {1006, "2026-03-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1007, "2026-03-10", 7500, "Expense", "", "Food", "Monthly groceries", 0},
        {1008, "2026-03-18", 3000, "Expense", "", "Entertainment", "Movie and dinner", 0},

        // APRIL
        {1009, "2026-04-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1010, "2026-04-20", 5000, "Expense", "", "Transportation", "Vehicle maintenance", 0},

        // MAY
        {1011, "2026-05-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1012, "2026-05-11", 9000, "Expense", "", "Food", "Grocery shopping", 0},
        {1013, "2026-05-25", 7000, "Expense", "", "Education", "Course fee", 0},

        // JUNE
        {1014, "2026-06-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1015, "2026-06-16", 6500, "Expense", "", "Utilities", "Electricity and internet", 0},

        // JULY
        {1016, "2026-07-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1017, "2026-07-09", 11000, "Expense", "", "Food", "Monthly groceries", 0},
        {1018, "2026-07-22", 4500, "Expense", "", "Transportation", "Fuel", 0},

        // AUGUST
        {1019, "2026-08-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1020, "2026-08-19", 12000, "Expense", "", "Entertainment", "Family outing", 0},

        // SEPTEMBER
        {1021, "2026-09-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1022, "2026-09-10", 10000, "Expense", "", "Food", "Grocery shopping", 0},
        {1023, "2026-09-24", 8000, "Expense", "", "Education", "Books and supplies", 0},

        // OCTOBER
        {1024, "2026-10-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1025, "2026-10-17", 7500, "Expense", "", "Utilities", "Monthly bills", 0},

        // NOVEMBER
        {1026, "2026-11-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1027, "2026-11-12", 13000, "Expense", "", "Food", "Monthly groceries", 0},
        {1028, "2026-11-26", 6000, "Expense", "", "Transportation", "Fuel and maintenance", 0},

        // DECEMBER
        {1029, "2026-12-05", 85000, "Income", "", "Others", "Monthly salary", 0},
        {1030, "2026-12-06", 15000, "Expense", "", "Entertainment", "December shopping", 0}
    };

    for(int i = 0; i < 30; i++) {

        transactions[i] = demoData[i];

        transactions[i].transaction_UserID = demoUserID;
        transactions[i].transaction_Account = demoAccount;

        transactionCount++;
    }

    cout << "30 demo transactions loaded successfully!\n";
    cout << "Demo user: " << users[0].name << endl;
    cout << "Transactions cover January to December 2026.\n";
}
void recordTransaction(User users[], int userCount, Transaction transactions[], int &transactionCount) {
    cout << "\n=== Record a transaction ===\n";
    if(userCount == 0) {
        cout << "No users found. Please add a user first.\n";
        return;   
    }
    if(transactionCount >= MAX_TRANSACTIONS) {
        cout << "Transaction limit reached.\n";
        return;
    }
    cout << "Users:\n";

    for(int i = 0; i < userCount; i++) {
        cout << "  " << users[i].userID
             << " - " << users[i].name << endl;
    }
    int searchID;

    cout << "Enter user ID (0 to cancel): ";
    cin >> searchID;

    if(searchID == 0) {
        return;
    }
    int userIndex = -1;

    for(int i = 0; i < userCount; i++) {
        if(users[i].userID == searchID) {
            userIndex = i;
            break;
        }
    }
    if(userIndex == -1) {
        cout << "User not found.\n";
        return;
    }
    cout << "Accounts for " << users[userIndex].name << ":\n";

    for(int i = 0; i < users[userIndex].accountCount; i++) {
        cout << "  " << i + 1 << ". "<< users[userIndex].accountNames[i] << endl;
    }
    int accountChoice;

    cout << "Choose an account number: ";
    cin >> accountChoice;
    if(accountChoice < 1 || accountChoice > users[userIndex].accountCount) {
        cout << "Invalid account selection.\n";
        return;
    }
    transactions[transactionCount].transaction_Account =
        users[userIndex].accountNames[accountChoice - 1];
    transactions[transactionCount].transaction_UserID =
        users[userIndex].userID;
    cout << "Date (YYYY-MM-DD): ";
    cin.ignore();
    getline(cin, transactions[transactionCount].transaction_Date);
    cout << "Type (Income / Expense): ";
    cin >> transactions[transactionCount].transaction_Type;

    while(transactions[transactionCount].transaction_Type != "Income" &&
          transactions[transactionCount].transaction_Type != "Expense") {
        cout << "Invalid type. Enter Income or Expense: ";
        cin >> transactions[transactionCount].transaction_Type;
    }
    cout << "Amount: ";
    cin >> transactions[transactionCount].transaction_Amount;
    while(transactions[transactionCount].transaction_Amount <= 0) {
        cout << "Please enter an amount greater than zero: ";
        cin >> transactions[transactionCount].transaction_Amount;
    }

    int categoryChoice;
    cout << "Categories:\n";
    for(int i = 0; i < NUM_CATEGORIES; i++) {
        cout << "  " << i + 1 << ". "<< categoryNames[i] << endl;
    }
    cout << "Choose a category number: ";

    while(!(cin >> categoryChoice) ||
      categoryChoice < 1 ||
      categoryChoice > NUM_CATEGORIES){
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Invalid category. Choose again: ";
}

    transactions[transactionCount].transaction_Category =
        categoryNames[categoryChoice - 1];
    cout << "Description: ";
    cin.ignore();
    getline(cin, transactions[transactionCount].transaction_Description);
    transactions[transactionCount].transactionID = transactionCount + 1;
    cout << "Transaction saved with ID "
         << transactions[transactionCount].transactionID << ".\n";
    transactionCount++;
}
void Budgets(User users[], int &userCount){
        cout<<"=== Budgets === \n";

         if(userCount == 0) {
        cout << "There are no users yet. Add a user first (main menu option 1).\n";
        return;   
        }

        cout<<"User:\n";
        for(int i = 0; i < userCount; i++){
            cout<<"  "<<users[i].userID<<" - "<<users[i].name<<endl;
        }
        int searchID;
        cout<<"Enter user ID (0 to cancel): ";
        cin>>searchID;
        if(searchID == 0){
            return;
        }
        int userindex = -1;
        for(int i = 0; i < userCount; i++){
            if(users[i].userID == searchID){
                userindex = i;
                break;
            }
        }
        if(userindex == -1){
            cout<<"User not found.";
            return;
        }
        int userChoice;
        do {
         cout<<"1. Set total monthly budget\n"
            <<"2. Set a category limit\n"
            <<"3. Set warning limit (percent)\n"
            <<"4. Set high-spending amount for single expenses\n"
            <<"5. View budget settings\n"
            <<"0. Back\n"
            <<"Choose an option: ";
            cin>>userChoice;
            switch(userChoice){
                case 1: {
                        double monthly_budget;
                        cout<<"Total monthly budget (0 to remove): ";
                        cin>>monthly_budget;
                        users[userindex].userBudget.totalMonthlyLimit = monthly_budget;
                        if(monthly_budget == 0){
                            break;
                        }
                        cout<<"Budget Saved.\n"
                            <<"\n";
                        break;
                    }
                case 2: {
                        cout<<"Categories: \n";
                        for(int i = 0; i < NUM_CATEGORIES; i++){
                            cout<<"  "<<i + 1<<". "<<categoryNames[i]<<endl;
                        }
                        int category_Choice;
                        cout<<"Choose a category number: ";
                        cin>>category_Choice;
                        while(category_Choice < 1 || category_Choice > NUM_CATEGORIES){
                            cout<<"Please enter a valid number. \n";
                            cin>>category_Choice;
                        }
                        int cat_Limit;
                        cout<<"Limit for transport per month (0 to remove the limit).\n"
                            <<"Limit: ";
                            cin>>cat_Limit;
                        users[userindex].userBudget.Category_Limit[category_Choice - 1] = cat_Limit;
                        cout<<"Budget Saved.\n"
                            <<"\n";
                        break;
                    }
                case 3: {
                        int user_Percent;
                        cout<<"Warn when this percent of a limit is used (1-100): ";
                        cin>>user_Percent;
                        if(user_Percent <= 0){
                            cout<<"Please enter a valid percentage.";
                            cin>>user_Percent;
                        }
                        users[userindex].userBudget.warningPercent = user_Percent;
                        cout<<"Budget Saved.\n"
                            <<"\n";
                        break;
                }
                case 4: {
                        double user_hs_choice;
                        cout<<"High-spending amount (0 to turn off): ";
                        cin>>user_hs_choice;
                        if(user_hs_choice == 0){
                            break;
                        }
                        users[userindex].userBudget.highSpendingAmount = user_hs_choice;
                        cout<<"Budget Saved.\n"
                            <<"\n";
                        break;
                }
                case 5: {
                    cout << fixed << setprecision(2);
                    cout<<"Budget Settings For - "<<users[userindex].name<<endl;
                    cout<<"  "<<"Total Monthly Budget: "<<users[userindex].userBudget.totalMonthlyLimit<<endl;
                    cout<<"  "<<"Warning Level: "<<users[userindex].userBudget.warningPercent<<endl;
                    cout<<"  "<<"High-Spending Amount: "<<users[userindex].userBudget.highSpendingAmount<<" (single expenses above this are flagged)"<<endl;
                    cout<<"  "<<"Category Limits: \n";
                    for(int i=0; i<NUM_CATEGORIES; i++){
                        cout<<"    "<<left << setw(18)<<categoryNames[i];
                        if(users[userindex].userBudget.Category_Limit[i] == 0){
                            cout<<right <<setw(10) <<"Not set"<<endl;
                        } else {
                            cout<< right <<setw(10)
                                << users[userindex].userBudget.Category_Limit[i]
                                <<endl;
                        }
                    }
                    cout<<"\n";
                    break;  
                }
                case 0:
                    return;
                default: cout<<"Please enter a whole number.\n"
                            <<"\n";
                        break;
            }
       } while (userChoice!=0);
}
/* Case 1 */
void addUser(User users[], int &userCount){
    
    cout<<"=== Add a user ===\n";
    if(userCount >= MAX_USERS){
    cout << "Maximum number of users reached.\n";
    return;
    }
        cout<<"User name: ";
        cin.ignore();
        getline(cin, users[userCount].name);
        cout<<"First account/wallet label (for example Cash or Bank): ";
            getline(cin, users[userCount].accountNames[0]);
            users[userCount].accountCount = 1;
        char choice = 'y';
        while(choice == 'y' || choice == 'Y') {
        cout << "Add another account/wallet? (y/n): ";
            cin >> choice;
            if(choice == 'n' || choice == 'N'){
                break;
            }
            cin.ignore();
            cout<<"Add account/wallet label: ";
            getline(cin, users[userCount].accountNames[users[userCount].accountCount]);
            users[userCount].accountCount++; 

        if(users[userCount].accountCount == MAX_ACCOUNTS){
            cout<<"Maximum number of Accounts reached.";
            break;
        }
    }
    users[userCount].userID = 1 + userCount;
    cout << "User created with ID " << users[userCount].userID << ".\n";
    userCount++;
}
void updateUser(User users[], int &userCount){
    cout<<"=== Update user details === \n";
    int searchID;
    cout<<"Users: \n";
    for(int i = 0; i < userCount; i++){
        cout<<users[i].userID <<" - "<<users[i].name<<endl;
    }
    cout<<"Enter user ID(0 to cancel): ";
    cin>>searchID;
    if(searchID == 0){
        return;
    }
    int index = -1;
    for(int i = 0; i < userCount; i++){
        if(users[i].userID == searchID){
            index = i;
            break;
        }
    }
    if(index == -1){
        cout<<"User not found.";
        return;
    }
    int choice;
    cout<<"1. Change name: \n"
        <<"2. Add an account/wallet label \n"
        <<"Choose an option: ";
        cin>>choice;
        cin.ignore();
        switch(choice){
            case 1: cout<<"New name: ";
                    getline(cin, users[index].name);
                    cout<<"Name updated. \n";
                    break;
            case 2: cout<<"New account/wallet label: ";
                    if(users[index].accountCount == MAX_ACCOUNTS){
                    cout<<"Maximum number of Accounts reached. \n";
                    break;
                    }
                    getline(cin, users[index].accountNames[users[index].accountCount]);
                    users[index].accountCount++;
                    cout<<"Account/Wallet updated. \n";
                    break;
            default: cout<<"Invalid choice \n";
                    break;
        }
}
void listUser(User users[], int &userCount){
    cout<<"=== Users === \n";
    cout << left
         << setw(6) << "ID"
         << setw(26) << "Name"
         << "Accounts\n";

    cout << "------------------------------------------------------------\n";
    for(int i = 0; i < userCount; i++){
        cout<< left
            <<setw(6) << users[i].userID
            <<setw(26) << users[i].name;

            for(int j = 0; j < users[i].accountCount; j++){
                cout<< users[i].accountNames[j];
                
                if(j < users[i].accountCount - 1){
                    cout<< ", ";
                }
            }
            cout<<endl;
        }
}
void userMenu(User users[], int &userCount){
    int choice;
    do {
    cout<<"=== Users and accounts ===\n";
    cout<<"1. Add a user\n"
    <<"2. Update user details\n"
    <<"3. List users\n"
    <<"0. Back\n"
    <<"Choose an option: ";
    cin>>choice;
    switch(choice){
        case 0: break;
        case 1: addUser(users, userCount);
                break;
        case 2: updateUser(users, userCount);
                break;
        case 3: listUser(users, userCount);
                break;
        default: cout<<"Please enter a whole number.";
                break;
    }
    }while(choice!=0);
}
void MainMenu(){
    cout<<"\n==========================================\n"
    <<"   PERSONAL FINANCE & BUDGET TRACKER\n"
    <<"==========================================\n"
    <<" 1. Users and accounts\n"
    <<" 2. Record income or expense\n"
    <<" 3. Budgets\n"
    <<" 4. Balances and cash flow\n"
    <<" 5. Unusual or high spending\n"
    <<" 6. Reports\n"
    <<" 7. Search transactions\n"
    <<" 8. Sort and view transactions\n"
    <<" 9. Load demo data\n"
    <<" 0. Save and exit\n"
    <<"Choose an option: ";
}

        /* Case 4 */

void CashBalance_Flow(User users[], int userCount, Transaction transactionsArray[], int transactionCount){
    cout<<"=== Balances and cash flow ===\n";
    if(userCount==0){
        cout << "There are no users yet. Add a user first (main menu option 1).\n";
        return; 
    }
    cout<<"User:\n";
        for(int i = 0; i < userCount; i++){
            cout<<"  "<<users[i].userID<<" - "<<users[i].name<<endl;
    }
    int searchID;
        cout<<"Enter user ID (0 to cancel): ";
        cin>>searchID;
        if(searchID == 0){
            return;
        }
        int userindex = -1;
        for(int i = 0; i < userCount; i++){
            if(users[i].userID == searchID){
                userindex = i;
                break;
            }
        }
        if(userindex == -1){
            cout<<"User not found.";
            return;
        }
        int user_Choice; 
    do{
        cout<<"1. Monthly Summary(Income, expenses, balance)\n"
        <<"2. Category totals for a month\n"
        <<"3. Compare a month with the previous month\n"
        <<"0. Back \n"
        <<"Choose an option: ";
    cin>>user_Choice;
    switch (user_Choice)
    {
        case 1: {

                int userYear, userMonth;
                cout << "Year (for example 2026): ";
                cin >> userYear;

                cout << "Month (1-12): ";
                cin >> userMonth;

                if(userMonth < 1 || userMonth > 12){
                    cout << "Invalid Month.\n";
                    break;
                }

                double total_Income = 0;
                double total_Expense = 0;

                for(int i = 0; i < transactionCount; i++){

                    if(transactionsArray[i].transaction_UserID == searchID){

                        string date = transactionsArray[i].transaction_Date;

                        if(date.size() >= 7){

                            int transactionYear = stoi(date.substr(0, 4));
                            int transactionMonth = stoi(date.substr(5, 2));

                            if(transactionYear == userYear &&
                            transactionMonth == userMonth){

                                if(transactionsArray[i].transaction_Type == "Income" ||
                                transactionsArray[i].transaction_Type == "income"){

                                    total_Income += transactionsArray[i].transaction_Amount;
                                }

                                else if(transactionsArray[i].transaction_Type == "Expense" ||
                                        transactionsArray[i].transaction_Type == "expense"){

                                    total_Expense += transactionsArray[i].transaction_Amount;
                                }
                            }
                        }
                    } else {
                        cout<<"No transaction record found on this ID.";
                    }
                }

                double balance = total_Income - total_Expense;

                cout << fixed << setprecision(2);

                cout << "\nMonthly summary for "
                    << users[userindex].name << " - "
                    << monthNames[userMonth - 1] << " "
                    << userYear << endl;

                cout << "  Total income   : " << setw(12) << total_Income << endl;
                cout << "  Total expenses : " << setw(12) << total_Expense << endl;
                cout << "  Balance        : " << setw(12) << balance << endl;

                if(balance >= 0){
                    cout << "Result: Saving of " << balance << " this month.\n";
                }
                else{
                    cout << "Result: Overspending of " << -balance << " this month.\n";
                }

                break;
                }

        case 2: {
                    int userYear, userMonth;
                    cout << "Year (for example 2026): ";
                    cin >> userYear;

                    cout << "Month (1-12): ";
                    cin >> userMonth;

                    if(userMonth < 1 || userMonth > 12){
                        cout << "Invalid Month.\n";
                        break;
                    }

                    double categorySpent[NUM_CATEGORIES] = {};

                    for(int i = 0; i < transactionCount; i++){

                        if(transactionsArray[i].transaction_UserID == searchID){

                            if(transactionsArray[i].transaction_Type == "Expense" ||
                            transactionsArray[i].transaction_Type == "expense"){

                                string date = transactionsArray[i].transaction_Date;

                                if(date.size() >= 7){

                                    int transactionYear = stoi(date.substr(0, 4));
                                    int transactionMonth = stoi(date.substr(5, 2));

                                    if(transactionYear == userYear &&
                                    transactionMonth == userMonth){

                                        for(int j = 0; j < NUM_CATEGORIES; j++){

                                            if(transactionsArray[i].transaction_Category == categoryNames[j]){

                                                categorySpent[j] += transactionsArray[i].transaction_Amount;
                                                break;
                                            }

                                            if(j == 1 &&
                                            (transactionsArray[i].transaction_Category == "transport" ||
                                                transactionsArray[i].transaction_Category == "Transport")){

                                                categorySpent[j] += transactionsArray[i].transaction_Amount;
                                                break;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    double totalSpent = 0;

                    cout << fixed << setprecision(2);

                    cout << "\nCategory totals for "
                        << users[userindex].name << " - "
                        << monthNames[userMonth - 1] << " "
                        << userYear << endl;

                    cout << left << setw(20) << "Category"
                        << right << setw(12) << "Spent"
                        << setw(12) << "Limit"
                        << setw(10) << "Used" << endl;

                    cout << "------------------------------------------------------\n";

                    for(int i = 0; i < NUM_CATEGORIES; i++){

                        double limit = users[userindex].userBudget.Category_Limit[i];

                        if(categorySpent[i] > 0 || limit > 0){

                            cout << left << setw(20) << categoryNames[i]
                                << right << setw(12) << categorySpent[i];

                            totalSpent += categorySpent[i];

                            if(limit > 0){

                                double percentage = (categorySpent[i] / limit) * 100;

                                cout << setw(12) << limit
                                    << setw(9) << percentage << "%";

                                if(categorySpent[i] > limit){
                                    cout << " OVER";
                                }
                            }
                            else{
                                cout << setw(12) << "Not set"
                                    << setw(10) << "-";
                            }

                            cout << endl;
                        }
                    }

                    cout << "------------------------------------------------------\n";

                    cout << left << setw(20) << "TOTAL"
                        << right << setw(12) << totalSpent << endl;

                    break;
                }
        case 3: {

                int userYear, userMonth;

                cout << "Year (for example 2026): ";
                cin >> userYear;

                cout << "Month (1-12): ";
                cin >> userMonth;

                if(userMonth < 1 || userMonth > 12){
                    cout << "Invalid Month.\n";
                    break;
                }

                // Calculate previous month
                int previousMonth = userMonth - 1;
                int previousYear = userYear;

                if(previousMonth == 0){
                    previousMonth = 12;
                    previousYear--;
                }

                // Current month totals
                double currentIncome = 0;
                double currentExpense = 0;

                // Previous month totals
                double previousIncome = 0;
                double previousExpense = 0;

                // Category expenses
                double currentCategory[NUM_CATEGORIES] = {};
                double previousCategory[NUM_CATEGORIES] = {};

                // Go through all transactions
                for(int i = 0; i < transactionCount; i++){

                    if(transactionsArray[i].transaction_UserID == searchID){

                        string date = transactionsArray[i].transaction_Date;

                        if(date.size() >= 7){

                            int transactionYear = stoi(date.substr(0, 4));
                            int transactionMonth = stoi(date.substr(5, 2));

                            bool isCurrentMonth =
                                transactionYear == userYear &&
                                transactionMonth == userMonth;

                            bool isPreviousMonth =
                                transactionYear == previousYear &&
                                transactionMonth == previousMonth;

                            if(isCurrentMonth || isPreviousMonth){

                                // Income
                                if(transactionsArray[i].transaction_Type == "Income" ||
                                transactionsArray[i].transaction_Type == "income"){

                                    if(isCurrentMonth){
                                        currentIncome += transactionsArray[i].transaction_Amount;
                                    }
                                    else{
                                        previousIncome += transactionsArray[i].transaction_Amount;
                                    }
                                }

                                // Expenses
                                else if(transactionsArray[i].transaction_Type == "Expense" ||
                                        transactionsArray[i].transaction_Type == "expense"){

                                    if(isCurrentMonth){
                                        currentExpense += transactionsArray[i].transaction_Amount;
                                    }
                                    else{
                                        previousExpense += transactionsArray[i].transaction_Amount;
                                    }

                                    // Find category
                                    for(int j = 0; j < NUM_CATEGORIES; j++){

                                        if(transactionsArray[i].transaction_Category == categoryNames[j]){

                                            if(isCurrentMonth){
                                                currentCategory[j] += transactionsArray[i].transaction_Amount;
                                            }
                                            else{
                                                previousCategory[j] += transactionsArray[i].transaction_Amount;
                                            }

                                            break;
                                        }

                                        // Support old transport category names
                                        if(j == 1 &&
                                        (transactionsArray[i].transaction_Category == "transport" ||
                                            transactionsArray[i].transaction_Category == "Transport")){

                                            if(isCurrentMonth){
                                                currentCategory[j] += transactionsArray[i].transaction_Amount;
                                            }
                                            else{
                                                previousCategory[j] += transactionsArray[i].transaction_Amount;
                                            }

                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                // Calculate balances
                double currentBalance = currentIncome - currentExpense;
                double previousBalance = previousIncome - previousExpense;

                // Prepare month labels
                string previousLabel =
                    monthNames[previousMonth - 1] + " " + to_string(previousYear);

                string currentLabel =
                    monthNames[userMonth - 1] + " " + to_string(userYear);

                // Display comparison
                cout << fixed << setprecision(2);

                cout << "\nComparison for " << users[userindex].name << ": "
                    << previousLabel << " -> " << currentLabel << "\n\n";

                cout << left << setw(18) << " "
                    << right << setw(14) << previousLabel
                    << setw(14) << currentLabel
                    << setw(14) << "Change" << endl;

                cout << "--------------------------------------------------------------\n";

                // Income
                cout << left << setw(18) << "Income"
                    << right << setw(14) << previousIncome
                    << setw(14) << currentIncome
                    << setw(14) << showpos << (currentIncome - previousIncome)
                    << noshowpos << endl;

                // Expenses
                cout << left << setw(18) << "Expenses"
                    << right << setw(14) << previousExpense
                    << setw(14) << currentExpense
                    << setw(14) << showpos << (currentExpense - previousExpense)
                    << noshowpos << endl;

                // Balance
                cout << left << setw(18) << "Balance"
                    << right << setw(14) << previousBalance
                    << setw(14) << currentBalance
                    << setw(14) << showpos << (currentBalance - previousBalance)
                    << noshowpos << endl;

                // Category comparison
                cout << "\nExpenses by category:\n";

                for(int i = 0; i < NUM_CATEGORIES; i++){

                    if(currentCategory[i] > 0 || previousCategory[i] > 0){

                        cout << left << setw(18) << categoryNames[i]
                            << right << setw(14) << previousCategory[i]
                            << setw(14) << currentCategory[i]
                            << setw(14) << showpos
                            << (currentCategory[i] - previousCategory[i])
                            << noshowpos << endl;
                    }
                }

                break;
        }
        default:
        cout<<"Please enter a valid option.\n";
        break;
    }
}while(user_Choice != 0);

}

        /* Case 5 */

void UnusualHigh_Spending(User users[], int userCount, Transaction transactionArray[], int transactionCount){
    cout<<"=== Unusual or high spending ===\n";
     if(userCount==0){
        cout << "There are no users yet. Add a user first (main menu option 1).\n";
        return; 
    }
    cout<<"User:\n";
        for(int i = 0; i < userCount; i++){
            cout<<"  "<<users[i].userID<<" - "<<users[i].name<<endl;
    }
    int searchID;
        cout<<"Enter user ID (0 to cancel): ";
        cin>>searchID;
        if(searchID == 0){
            return;
        }
        int userindex = -1;
        for(int i = 0; i < userCount; i++){
            if(users[i].userID == searchID){
                userindex = i;
                break;
            }
        }
        if(userindex == -1){
            cout<<"User not found.";
            return;
        }
        int userYear, userMonth;
        cout<<"Year (for example 2026): ";
        cin>> userYear;
        cout<<"Month (1-12): ";
        cin>>userMonth;
        while(userMonth < 1 || userMonth > 12){
            cout<<"Invalid month.\n";
            cout<<"Please enter again: ";
            cin>>userMonth;

        }

        cout<<endl;
        double totalExpenses = 0;
        double categorySpent[NUM_CATEGORIES] = {};
        for(int i = 0; i < transactionCount; i++){
            if(transactionArray[i].transaction_UserID == searchID){
                string date = transactionArray[i].transaction_Date;
                if(date.size() >=7 ){
                    int transactionYear = stoi(date.substr(0,4));
                    int transactionMonth = stoi(date.substr(5,2));
                    if(transactionYear == userYear && transactionMonth == userMonth){
                        if(transactionArray[i].transaction_Type == "Expense" || transactionArray[i].transaction_Type == "expense" ){
                            totalExpenses += transactionArray[i].transaction_Amount;
                            for(int j = 0; j<NUM_CATEGORIES; j++){
                                if(transactionArray[i].transaction_Category == categoryNames[j]){
                                    categorySpent[j] += transactionArray[i].transaction_Amount;
                                }
                            }
                        }
                    }
                }

            }
        }
        cout<<fixed<<setprecision(2);
        double Cat_ex_ceeding = 0;
        double total_Exceeding = 0;
        double high_Exceeding = 0;
        cout<<"Checking "<<users[userindex].name<<" for "<<monthNames[userMonth - 1]<<" "<<userYear
            <<" using these rules: \n"
            <<"  Rule 1: A category is flagged if its spending is above its category limit.\n"
            <<"  Rule 2: The month is flagged if total expenses are above the total budget.\n"
            <<"  Rule 3: An expense is flagged if its amount is above your high-spending amount.\n"
            <<"  Rule 4: An expense is flagged if it was saved while a budget was already exceeded.\n";
            cout<<endl;
            cout << "[Rule 1] Categories above their limit:\n";

                bool hasCategoryBudget = false;
                for(int i = 0; i < NUM_CATEGORIES; i++){
                    if(users[userindex].userBudget.Category_Limit[i] > 0){
                        hasCategoryBudget = true;
                        break;
                    }
                }
                if(!hasCategoryBudget){
                    cout << "    No category budgets set.\n";
                }
                else{
                    bool categoryExceeds = false;

                    for(int k = 0; k < NUM_CATEGORIES; k++){

                        if(users[userindex].userBudget.Category_Limit[k] > 0 &&
                        categorySpent[k] > users[userindex].userBudget.Category_Limit[k]){

                            Cat_ex_ceeding = categorySpent[k] -
                                            users[userindex].userBudget.Category_Limit[k];

                            cout << "    [FLAGGED] " << categoryNames[k]
                                << " : spent " << categorySpent[k]
                                << " limit " << users[userindex].userBudget.Category_Limit[k]
                                << " -> over by " << Cat_ex_ceeding << endl;

                            categoryExceeds = true;
                        }
                    }
                    if(!categoryExceeds){
                        cout << "    None above the category limit.\n";
                    }
                }
        
               cout << "[Rule 2] Total spending compared with the total monthly budget:\n";
                if(users[userindex].userBudget.totalMonthlyLimit <= 0){
                    cout << "    No total monthly budget set.\n";
                }
                else if(totalExpenses > users[userindex].userBudget.totalMonthlyLimit){
                    total_Exceeding = totalExpenses - users[userindex].userBudget.totalMonthlyLimit;
                    cout << "    [FLAGGED] Spent " << totalExpenses
                        << ", budget " << users[userindex].userBudget.totalMonthlyLimit
                        << " -> over by " << total_Exceeding << endl;
                }
                else{
                    cout << "    None above the total monthly limit.\n";
                }
                cout << "[Rule 3] Expenses above your high-spending amount:\n";
                bool highSpendingFound = false;
                if(users[userindex].userBudget.highSpendingAmount <= 0){
                    cout << "    No high-spending amount set.\n";
                }
                else{

                for(int i = 0; i < transactionCount; i++){
                    if(transactionArray[i].transaction_UserID == searchID){
                        string date = transactionArray[i].transaction_Date;
                        if(date.size() >= 7){
                            int transactionYear = stoi(date.substr(0,4));
                            int transactionMonth = stoi(date.substr(5,2));
                            if(transactionYear == userYear && transactionMonth == userMonth){
                                if(transactionArray[i].transaction_Type == "Expense" ||
                                transactionArray[i].transaction_Type == "expense"){
                                    if(transactionArray[i].transaction_Amount >
                                    users[userindex].userBudget.highSpendingAmount){
                                        if(!highSpendingFound){
                                            cout << left
                                                << setw(6)  << "ID"
                                                << setw(6)  << "User"
                                                << setw(13) << "Date"
                                                << setw(10) << "Type"
                                                << setw(16) << "Category"
                                                << setw(13) << "Account"
                                                << right << setw(12) << "Amount"
                                                << "  Description\n";
                                            cout << string(96, '-') << endl;
                                        }
                                        cout << left
                                            << setw(6)  << transactionArray[i].transactionID
                                            << setw(6)  << transactionArray[i].transaction_UserID
                                            << setw(13) << transactionArray[i].transaction_Date
                                            << setw(10) << transactionArray[i].transaction_Type
                                            << setw(16) << transactionArray[i].transaction_Category
                                            << setw(13) << transactionArray[i].transaction_Account
                                            << right << setw(12) << fixed << setprecision(2)
                                            << transactionArray[i].transaction_Amount
                                            << "  " << transactionArray[i].transaction_Description
                                            << endl;

                                        cout << "      Why flagged: "
                                            << transactionArray[i].transaction_Amount
                                            << " is above your high-spending amount of "
                                            << users[userindex].userBudget.highSpendingAmount
                                            << ".\n";
                                        highSpendingFound = true;
                                    }
                                }
                            }
                        }
                    }
                }
                if(!highSpendingFound){
                    cout << "    No high spending found.\n";
                }
            }

        }

        /* Case 6 */ 

void monthlyReport(User users[], int &userCount,
                   Transaction transactionArray[], int &transactionCount){

    cout << "\n=== Monthly financial report ===\n";

    if(userCount == 0){
        cout << "There are no users yet. Add a user first (main menu option 1).\n";
        return;
    }
    cout << "Users:\n";

    for(int i = 0; i < userCount; i++){
        cout << "  " << users[i].userID << " - "
             << users[i].name << endl;
    }
    int searchID;

    cout << "Enter user ID (0 to cancel): ";
    cin >> searchID;

    if(searchID == 0){
        return;
    }

    int userindex = -1;

    for(int i = 0; i < userCount; i++){
        if(users[i].userID == searchID){
            userindex = i;
            break;
        }
    }

    if(userindex == -1){
        cout << "User not found.\n";
        return;
    }

    int userYear, userMonth;

    cout << "Year (for example 2026): ";
    cin >> userYear;

    cout << "Month (1-12): ";
    cin >> userMonth;

    while(userMonth < 1 || userMonth > 12){
        cout << "Invalid Month.\n";
        cout << "Please enter month again (1-12): ";
        cin >> userMonth;
    }

    double total_Income = 0;
    double total_Expense = 0;
    double categorySpent[NUM_CATEGORIES] = {};

    for(int i = 0; i < transactionCount; i++){

        if(transactionArray[i].transaction_UserID == searchID){

            string date = transactionArray[i].transaction_Date;

            if(date.size() >= 7){
                int transactionYear = stoi(date.substr(0, 4));
                int transactionMonth = stoi(date.substr(5, 2));
                if(transactionYear == userYear &&
                   transactionMonth == userMonth){
                    if(transactionArray[i].transaction_Type == "Income" ||
                       transactionArray[i].transaction_Type == "income"){
                        total_Income += transactionArray[i].transaction_Amount;
                    }
                    else if(transactionArray[i].transaction_Type == "Expense" ||
                            transactionArray[i].transaction_Type == "expense"){
                        total_Expense += transactionArray[i].transaction_Amount;
                        for(int j = 0; j < NUM_CATEGORIES; j++){
                            if(transactionArray[i].transaction_Category == categoryNames[j]){
                                categorySpent[j] += transactionArray[i].transaction_Amount;
                            }
                        }
                    }
                }
            }
        }
    }

    cout << fixed << setprecision(2);

    double balance = total_Income - total_Expense;

    cout << "\nMonthly summary for " << users[userindex].name
         << " - " << monthNames[userMonth - 1] << " "
         << userYear << "\n";
    cout << "  " << left << setw(17) << "Total income"
         << ": " << right << setw(12) << total_Income << endl;
    cout << "  " << left << setw(17) << "Total expenses"
         << ": " << right << setw(12) << total_Expense << endl;
    cout << "  " << left << setw(17) << "Balance"
         << ": " << right << setw(12) << balance << endl;
    if(balance > 0){
        cout << "  Result: savings of " << balance << " this month.\n";
    }
    else if(balance < 0){
        cout << "  Result: deficit of " << -balance << " this month.\n";
    }
    else{
        cout << "  Result: savings of 0.00 this month.\n";
    }

    cout << "\nCategory totals for " << users[userindex].name
         << " - " << monthNames[userMonth - 1] << " "
         << userYear << "\n";

    cout << left
         << setw(22) << "Category"
         << right
         << setw(12) << "Spent"
         << setw(12) << "Limit"
         << setw(10) << "Used" << endl;

    cout << string(56, '-') << endl;

    for(int i = 0; i < NUM_CATEGORIES; i++){

        double limit = users[userindex].userBudget.Category_Limit[i];
        double used = 0;
        if(limit > 0){
            used = (categorySpent[i] / limit) * 100;
        }
        cout << left
             << setw(22) << categoryNames[i]
             << right
             << setw(12) << categorySpent[i]
             << setw(12) << limit
             << setw(9) << used << "%" << endl;
    }
    cout << string(56, '-') << endl;
    cout << left << setw(22) << "TOTAL"
         << right << setw(12) << total_Expense << endl;
    cout << "\nIncome versus expenses\n";
    cout << "  Income  : " << total_Income << endl;
    cout << "  Expenses: " << total_Expense << endl;
    // Largest expenses
cout << "\nLargest expenses\n";

double largestExpense = 0;

for(int i = 0; i < transactionCount; i++){
    if(transactionArray[i].transaction_UserID != searchID)
        continue;
    if(transactionArray[i].transaction_Type != "Expense" &&
       transactionArray[i].transaction_Type != "expense")
        continue;
    string date = transactionArray[i].transaction_Date;
    if(date.size() < 7)
        continue;
    int year = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    if(year == userYear && month == userMonth){
        if(transactionArray[i].transaction_Amount > largestExpense){
            largestExpense = transactionArray[i].transaction_Amount;
        }
    }
    }
if(largestExpense == 0){
    cout << "  No expenses in this month.\n";
}
else{
    for(int i = 0; i < transactionCount; i++){
        if(transactionArray[i].transaction_UserID != searchID)
            continue;
        if(transactionArray[i].transaction_Type != "Expense" &&
           transactionArray[i].transaction_Type != "expense")
            continue;
        string date = transactionArray[i].transaction_Date;
        if(date.size() < 7)
            continue;
        int year = stoi(date.substr(0, 4));
        int month = stoi(date.substr(5, 2));
        if(year == userYear && month == userMonth &&
           transactionArray[i].transaction_Amount == largestExpense){
            cout << "  " << transactionArray[i].transaction_Amount
                 << " - " << transactionArray[i].transaction_Category
                 << " (" << date << ")\n";
        }
    }
}
    else{
        cout << "  " << transactionArray[largestExpenseIndex].transaction_Amount
             << " - " << transactionArray[largestExpenseIndex].transaction_Category
             << " (" << transactionArray[largestExpenseIndex].transaction_Date
             << ")\n";
    }
}

void Category_by_month(User users[], int &userCount,
                       Transaction transactionArray[], int &transactionCount){

    cout << "\n=== Category-by-month spending report ===\n";

    if(userCount == 0){
        cout << "There are no users yet. Add a user first (main menu option 1).\n";
        return;
    }

    cout << "Users:\n";

    for(int i = 0; i < userCount; i++){
        cout << "  " << users[i].userID << " - "
             << users[i].name << endl;
    }

    int searchID;

    cout << "Enter user ID (0 to cancel): ";
    cin >> searchID;

    if(searchID == 0){
        return;
    }

    int userindex = -1;

    for(int i = 0; i < userCount; i++){
        if(users[i].userID == searchID){
            userindex = i;
            break;
        }
    }

    if(userindex == -1){
        cout << "User not found.\n";
        return;
    }

    int userYear, userMonth;

    cout << "Year (for example 2026): ";
    cin >> userYear;

    cout << "Month (1-12): ";
    cin >> userMonth;

    while(userMonth < 1 || userMonth > 12){
        cout << "Invalid Month.\n";
        cout << "Please enter month again (1-12): ";
        cin >> userMonth;
    }
    int reportMonths[6];
    int reportYears[6];

    for(int i = 0; i < 6; i++){

        int month = userMonth - 5 + i;
        int year = userYear;

        while(month <= 0){
            month += 12;
            year--;
        }

        reportMonths[i] = month;
        reportYears[i] = year;
    }

    // Two-dimensional array for category spending
    double categoryMonth[NUM_CATEGORIES][6] = {};

    // Read and categorize transactions
    for(int i = 0; i < transactionCount; i++){

        if(transactionArray[i].transaction_UserID == searchID){

            if(transactionArray[i].transaction_Type == "Expense" ||
               transactionArray[i].transaction_Type == "expense"){

                string date = transactionArray[i].transaction_Date;

                if(date.size() >= 7){

                    int transactionYear = stoi(date.substr(0, 4));
                    int transactionMonth = stoi(date.substr(5, 2));

                    for(int m = 0; m < 6; m++){

                        if(transactionYear == reportYears[m] &&
                           transactionMonth == reportMonths[m]){

                            for(int j = 0; j < NUM_CATEGORIES; j++){

                                if(transactionArray[i].transaction_Category == categoryNames[j]){

                                    categoryMonth[j][m] += transactionArray[i].transaction_Amount;
                                    break;
                                }
                            }

                            break;
                        }
                    }
                }
            }
        }
    }
    double rowTotal[NUM_CATEGORIES] = {};
    double columnTotal[6] = {};
    double grandTotal = 0;

    for(int j = 0; j < NUM_CATEGORIES; j++){

        for(int m = 0; m < 6; m++){

            rowTotal[j] += categoryMonth[j][m];
            columnTotal[m] += categoryMonth[j][m];
        }

        grandTotal += rowTotal[j];
    }

    cout << fixed << setprecision(2);

    cout << "\nExpenses by category and month for "
         << users[userindex].name << "\n\n";

    cout << left << setw(20) << "Category";

    for(int m = 0; m < 6; m++){

        string monthLabel = monthNames[reportMonths[m] - 1]
                            + " " + to_string(reportYears[m] % 100);

        cout << right << setw(10) << monthLabel;
    }

    cout << setw(12) << "Row total" << endl;

    cout << string(92, '-') << endl;

    for(int j = 0; j < NUM_CATEGORIES; j++){

        cout << left << setw(20) << categoryNames[j];

        for(int m = 0; m < 6; m++){
            cout << right << setw(10) << categoryMonth[j][m];
        }

        cout << setw(12) << rowTotal[j] << endl;
    }
    cout << string(92, '-') << endl;

    cout << left << setw(20) << "Column total";

    for(int m = 0; m < 6; m++){
        cout << right << setw(10) << columnTotal[m];
    }
    cout << setw(12) << grandTotal << endl;
}

void Reports(User users[], int &userCount,
             Transaction transactionArray[], int &transactionCount){
    int userChoice;
    do{
        cout << "\n=== Reports ===\n"
             << "1. Monthly report (summary, categories, income vs expenses, largest expenses)\n"
             << "2. Category-by-month table (with row and column totals)\n"
             << "0. Back\n"
             << "Choose an option: ";
        cin >> userChoice;
        switch(userChoice){
            case 1:
                monthlyReport(users, userCount, transactionArray, transactionCount);
                break;
            case 2:
                Category_by_month(users,userCount, transactionArray, transactionCount);
                break;
            case 0:
                break;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    }while(userChoice != 0);
}
 
        /* Saving Data into Text files  */

void saveUsers(User users[], int userCount){

    ofstream outFile("users.txt");
    if(!outFile){
        cout << "Could not open users.txt for saving.\n";
        return;
    }
    for(int i = 0; i < userCount; i++){
        outFile << users[i].userID << "\n";
        outFile << users[i].name << "\n";
        outFile << users[i].accountCount << "\n";
        for(int j = 0; j < users[i].accountCount; j++){
            outFile << users[i].accountNames[j] << "\n";
        }
    }
    outFile.close();
}
void saveTransaction(Transaction transactionsArray[], int transactionCount){
    ofstream outFile("transactions.txt");
    if(!outFile){
        cout << "Could not open transactions.txt for saving.\n";
        return;
    }
    for(int i = 0; i < transactionCount; i++){
        outFile << transactionsArray[i].transactionID << "\n";
        outFile << transactionsArray[i].transaction_UserID << "\n";
        outFile << transactionsArray[i].transaction_Date << "\n";
        outFile << transactionsArray[i].transaction_Amount << "\n";
        outFile << transactionsArray[i].transaction_Type << "\n";
        outFile << transactionsArray[i].transaction_Account << "\n";
        outFile << transactionsArray[i].transaction_Category << "\n";
        outFile << transactionsArray[i].transaction_Description << "\n";
    }
    outFile.close();
}
void saveBudget(User users[], int userCount){
    ofstream outFile("budgets.txt");
    if(!outFile){
        cout << "Could not open budgets.txt for saving.\n";
        return;
    }
    outFile << fixed << setprecision(2);
    for(int i = 0; i < userCount; i++){
        outFile << users[i].userID << "\n";
        outFile << users[i].userBudget.totalMonthlyLimit << "\n";
        outFile << users[i].userBudget.warningPercent << "\n";
        outFile << users[i].userBudget.highSpendingAmount << "\n";
        for(int j = 0; j < NUM_CATEGORIES; j++){
            outFile << users[i].userBudget.Category_Limit[j] << "\n";
        }
    }
    outFile.close();
}
void loadUsers(User users[], int &userCount){
    userCount = 0;
    ifstream inFile("users.txt");
    if(!inFile){
        return;
    }
    while(userCount < MAX_USERS){
        if(!(inFile >> users[userCount].userID)){
            break;
        }
        inFile.ignore(1000, '\n');
        getline(inFile, users[userCount].name);
        inFile >> users[userCount].accountCount;
        inFile.ignore(1000, '\n');
        for(int j = 0; j < users[userCount].accountCount; j++){
            getline(inFile, users[userCount].accountNames[j]);
        }
        userCount++;
    }
    inFile.close();
}
void loadTransactions(Transaction transactionsArray[], int &transactionCount){

    transactionCount = 0;

    ifstream inFile("transactions.txt");

    if(!inFile){
        return;
    }

    while(transactionCount < MAX_TRANSACTIONS){

        if(!(inFile >> transactionsArray[transactionCount].transactionID)){
            break;
        }

        inFile >> transactionsArray[transactionCount].transaction_UserID;
        inFile.ignore(1000, '\n');

        getline(inFile, transactionsArray[transactionCount].transaction_Date);

        inFile >> transactionsArray[transactionCount].transaction_Amount;
        inFile.ignore(1000, '\n');

        getline(inFile, transactionsArray[transactionCount].transaction_Type);
        getline(inFile, transactionsArray[transactionCount].transaction_Account);
        getline(inFile, transactionsArray[transactionCount].transaction_Category);
        getline(inFile, transactionsArray[transactionCount].transaction_Description);

        transactionCount++;
    }

    inFile.close();
}
void loadBudgets(User users[], int userCount){

    ifstream inFile("budgets.txt");

    if(!inFile){
        return;
    }
    int savedUserID;
    while(inFile >> savedUserID){
        int index = -1;
        for(int i = 0; i < userCount; i++){
            if(users[i].userID == savedUserID){
                index = i;
                break;
            }
        }
        double totalLimit;
        int warning;
        double highSpending;
        inFile >> totalLimit;
        inFile >> warning;
        inFile >> highSpending;
        double categoryLimits[NUM_CATEGORIES];
        for(int j = 0; j < NUM_CATEGORIES; j++){
            inFile >> categoryLimits[j];
        }
        if(!inFile){
            break;
        }
        if(index != -1){
            users[index].userBudget.totalMonthlyLimit = totalLimit;
            users[index].userBudget.warningPercent = warning;
            users[index].userBudget.highSpendingAmount = highSpending;

            for(int j = 0; j < NUM_CATEGORIES; j++){
                users[index].userBudget.Category_Limit[j] = categoryLimits[j];
            }
        }
    }
    inFile.close();
}

int main(){
    int user_Choice;
    User users[MAX_USERS];
    int userCount = 0;
    Transaction transactionsArray[MAX_TRANSACTIONS];
    int transactionCount = 0;
    loadUsers(users, userCount);
    loadTransactions(transactionsArray, transactionCount);
    loadBudgets(users, userCount);
    int budgetCount = 0;
    for(int i = 0; i < userCount; i++){

    bool hasBudget = false;

    if(users[i].userBudget.totalMonthlyLimit > 0 ||
       users[i].userBudget.warningPercent > 0 ||
       users[i].userBudget.highSpendingAmount > 0){

        hasBudget = true;
    }
    for(int j = 0; j < NUM_CATEGORIES; j++){
        if(users[i].userBudget.Category_Limit[j] > 0){
            hasBudget = true;
        }
    }
    if(hasBudget){
        budgetCount++;
    }
    }

    cout << "Loaded " << userCount << " user(s), "
     << budgetCount << " budget(s) and "
     << transactionCount << " transaction(s) from files.\n";

    do{
        MainMenu();
        cin>>user_Choice;
            switch(user_Choice){
                case 1:
                    userMenu(users, userCount);
                    break;
                case 2:
                    recordTransaction(users, userCount, transactionsArray, transactionCount);
                    break;
                case 3:
                    Budgets(users, userCount);
                    break;
                case 4:
                    CashBalance_Flow(users, userCount, transactionsArray, transactionCount);
                    break;
                case 5:
                    UnusualHigh_Spending(users, userCount, transactionsArray, transactionCount);
                    break;
                case 6:
                    Reports(users, userCount, transactionsArray, transactionCount);
                    break;
                case 7:
                    cout<<"Search transactions feature not implemented yet.\n";
                    break;
                case 8:
                    cout<<"Sort and view transactions feature not implemented yet.\n";
                    break;
                case 9:
                    loadDemoData(users, userCount, transactionsArray, transactionCount);
                    break;

                case 0:
                    saveUsers(users, userCount);
                    saveTransaction(transactionsArray, transactionCount);
                    saveBudget(users, userCount);
                    cout<<"Saving and exiting.\n";
                    break;
                default:
                    cout<<"Invalid choice. Please try again.\n";
            }
    }while(user_Choice!=0);
return 0;

}