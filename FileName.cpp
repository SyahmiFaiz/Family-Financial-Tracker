#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <conio.h>
#include <mysql.h> 
#include <iomanip>
#include <vector>
#include <ctime>
#include <limits>
#include <windows.h>
#include <sstream>

using namespace std;

//PARENT FUNCTION
void ParentLogin();
void ParentBudget();
void EditBudgets();
void InsertBudget();
void UpdateBudgetLimits();
void AddBudget();
void DeleteBudget();
void ViewChildBudget();
void ViewAllUsers();
void RequestRespond();
void RespondToRequest();
void ApprovedBudget(int requestID);
void UpdateRequestStatus(int requestID);
void AddIncomeReq(int userID,double reqAmount);
void DisplayBudgets(int userID);
void ChildAccount();
void Register();
void SetBudgetLimits(string username);
int GetUserID(string username);
void DeleteUser();
void ParentReport();
void MonthBudgetParent();
void ExpenseReportParent();
void viewbudgetOnly();

//CHILD FUNCTION
void ChildLogin();
void MainMenu();
void Transaction();
void BudgetMenu();
void ViewBudget();
void MonthBudget();
void AddExpenses();
void AddIncome();
void RequestChild();
void ViewRequested();
void MakeRequest();
void ExpenseReport();
string MonthToString(int month, int year);





int loggedInUserID;
int qstate;
MYSQL* conn;
MYSQL_ROW row;
MYSQL_RES* res;
const int MAX_STREAMSIZE = 32767; // Replace with a suitable value



class db_response
{
public:
    static void ConnectionFunction()
    {
        conn = mysql_init(0);
        if (conn)
            cout << "" << endl;
        else
            cout << "Failed To Connect!" << endl;

        conn = mysql_real_connect(conn, "localhost", "root", "", "financialtracker", 3306, NULL, 0);
        if (conn)
            cout << "" << endl;
        else
            cout << "Failed To Connect!" << endl;
    }
};


int main() {
    system("cls");
    system("Color 0A");
    db_response::ConnectionFunction();

    int choise;
    string dummy;
    cout << "\t\t\t\t\t\t\t\t   $$$$$$    $$$$$$$$   $$$$$$$$ " << endl;
    cout << "\t\t\t\t\t\t\t\t  $$    $$   $$            $$    " << endl;
    cout << "\t\t\t\t\t\t\t\t  $$         $$            $$    " << endl;
    cout << "\t\t\t\t\t\t\t\t  $$         $$$$$         $$    " << endl;
    cout << "\t\t\t\t\t\t\t\t  $$         $$            $$    " << endl;
    cout << "\t\t\t\t\t\t\t\t  $$    $$   $$            $$    " << endl;
    cout << "\t\t\t\t\t\t\t\t   $$$$$$    $$            $$    " << endl;

    cout << "\n\n\t\t\t\t\t\t\t\t--- CHILDREN FINANCIAL TRACKER ---\n" << endl;
    cout << "\t\t\t\t\t\t\t\t\t1. Child Login" << endl;
    cout << "\t\t\t\t\t\t\t\t\t2. Parent Login" << endl;
    cout << "\t\t\t\t\t\t\t\t\t3. Exit" << endl << endl;
    cout << "\t\t\t\t\t\t\t\t\tEnter your Choose: ";
    cin >> choise;

    getline(cin, dummy);

    switch (choise)
    {
    case 1:
        ChildLogin();
        break;
    case 2:
        ParentLogin();
        break;
    case 3:
        cout << "Program Exiting..." << endl;
        exit(0);
    default:
        cout << "\nPlease choose between 1 - 3. Press Enter To Continue...";
        _getch(); 
        system("cls");
        main();
        break;
    }

    return 0;
}


void ChildLogin()
{
    system("cls");
    string password, username;

    cout << "\n\n\t\t\t\t\t\t\t\t--- CHILDREN LOGIN ---\n" << endl;
    cout << "\t\t\t\t\t\t\t\tUsername: ";
    cin >> username;
    cout << "\t\t\t\t\t\t\t\tPassword: ";
    char ch;
    while ((ch = _getch()) != 13) {
        password += ch;
        cout << '*';
    }

    string checkUser_query = "select UserId from User where username = '" + username + "' and password = '" + password + "'";
    const char* cu = checkUser_query.c_str();
    qstate = mysql_query(conn, cu);

    if (!qstate)
    {
        res = mysql_store_result(conn);
        if (res->row_count == 1) {
            while (row = mysql_fetch_row(res))
                loggedInUserID = stoi(row[0]);  // Convert the user ID to integer and store it
            MainMenu();
        }
        else
        {
            char c;
            cout << "\n\n\t\t\t\t\t\tInvalid username or password. Want to try again? (y/n): ";
            cin >> c;
            if (c == 'y' || c == 'Y')
                ChildLogin();
            else
                main();
        }
    }
    else
        cout << "Query Execution Problem!" << mysql_errno(conn) << endl;
}

void ParentLogin()
{
    system("cls");
    string password;

    for (int attempt = 0; attempt < 3; ++attempt) {
        system("cls");
        cout << "\n\n\t\t\t\t\t\t\t\t----- PARENT LOGIN -----\n" << endl;
        cout << "\t\t\t\t\t\t\t\tEnter the Password: ";

        char ch;
        while ((ch = _getch()) != 13) {
            password += ch;
            cout << '*';
        }

        if (password == "ami12345") {
            cout << "Authentication successful. " << endl;
            system("CLS");
            ParentBudget();
            break;
        }
        else {
            char c;
            if (attempt < 2) {
                cout << "\n\nInvalid password. Want to try again? (y/n): ";
                cin >> c;
                if (c != 'y' && c != 'Y') {
                    main();
                    return;
                }
            }
            else {
                cout << "\n\nYou have reached the maximum number of attempts. Exiting the program." << endl;
                exit(0);
            }

        }
    }
}


//Parent Function
void ParentBudget() {
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t------ PARENT MENU ------\n" << endl;
    cout << "\t\t\t\t\t\t\t\t1. Budget MAnagement" << endl;
    cout << "\t\t\t\t\t\t\t\t2. View Budget" << endl;
    cout << "\t\t\t\t\t\t\t\t3. View Child Request" << endl;
    cout << "\t\t\t\t\t\t\t\t4. Child Account" << endl;
    cout << "\t\t\t\t\t\t\t\t5. Children Budget Report" << endl;
    cout << "\t\t\t\t\t\t\t\t6. Exit" << endl;
    cout << "\n\t\t\t\t\t\t\t\tPlease enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        EditBudgets();
        break;
    case 2:
        ViewChildBudget();
        break;
    case 3:
        RequestRespond();
        break;
    case 4:
        ChildAccount();
        break;
    case 5:
        ParentReport();
        break;
    case 6:
        main();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        ParentBudget();
    }
}


void EditBudgets() {
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t----- BUDGET MANAGEMENT -----\n" << endl;
    cout << "\t\t\t\t\t\t\t\t1. Insert Budget" << endl;
    cout << "\t\t\t\t\t\t\t\t2. Update Budget Limits" << endl;
    cout << "\t\t\t\t\t\t\t\t3. Add Budget" << endl;
    cout << "\t\t\t\t\t\t\t\t4. Delete Budget" << endl;
    cout << "\t\t\t\t\t\t\t\t5. Exit" << endl;
    cout << "\n\t\t\t\t\t\t\t\tPlease enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        InsertBudget();
        break;
    case 2:
        UpdateBudgetLimits();
        break;
    case 3:
        AddBudget();
        break;
    case 4:
        DeleteBudget();
        break;
    case 5:
        ParentBudget();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        EditBudgets();
    }
}

void InsertBudget() {
    system("cls");

    // Display the list of available users
    cout << "\n----- View All Users -----\n" << endl;

    // Select all users
    ViewAllUsers();

    int userID;
    cout << "Enter the User ID to insert income: ";
    cin >> userID;

    // Display available budgetIDs for the user
    DisplayBudgets(userID);

    int budgetID;
    cout << "Enter the Budget ID to allocate the income: ";
    cin >> budgetID;

    // Get the income amount from the user
    double incomeAmount;
    cout << "Enter the Income Amount: $";
    cin >> incomeAmount;

   

    // Insert income into 'income' table
    string insert_income_query = "INSERT INTO income (userID, budgetID, incomeAmount) VALUES ('" +
        to_string(userID) + "', '" +
        to_string(budgetID) + "', '" +
        to_string(incomeAmount) + "')";
    const char* q_insert_income = insert_income_query.c_str();
    qstate = mysql_query(conn, q_insert_income);

    if (qstate) {
        cout << "Error inserting income. Query Execution Problem!" << mysql_errno(conn) << endl;
    }
    else {
        cout << "Income added successfully to Budget ID " << budgetID << " for User ID " << userID << "." << endl;
    }

    _getch();
    EditBudgets();
}

void UpdateBudgetLimits() {
    system("cls");

    cout << "\n----- Set Budget Limits -----\n" << endl;

    // Display the list of all children (users)
    string select_children_query = "SELECT userID, Username FROM user";
    const char* q_children = select_children_query.c_str();
    qstate = mysql_query(conn, q_children);

    if (!qstate) {
        res = mysql_store_result(conn);
        cout << setfill('-') << setw(41) << "" << setfill(' ') << endl;
        cout << "| User ID" << "\t       | "<< left << setw(15) << "Username"<< left <<setw(15) << "|" << endl;
        cout << setfill('-') << setw(41) << "" << setfill(' ') << endl;

        while (row = mysql_fetch_row(res)) {
            int childUserID = stoi(row[0]);
            string childUsername = row[1];
            cout << "| " <<  left << setw(20) << childUserID <<  " | " << left << setw(15) << childUsername << "|" << endl;
        }
        cout << setfill('-') << setw(41) << "" << setfill(' ') << endl;
        cout << endl;
    }
    else {
        cout << "Error fetching child data from 'user' table. Query Execution Problem!" << mysql_errno(conn) << endl;
        return;  // exit function if there's an error
    }

    int selectedChildUserID;
    double budgetLimit;

    cout << "\nEnter User ID for setting budget limit: ";
    cin >> selectedChildUserID;

    // Validate if the entered user ID corresponds to a child
    bool childExists = false;
    mysql_data_seek(res, 0);  // reset the result set to the beginning

    while (row = mysql_fetch_row(res)) {
        int childUserID = stoi(row[0]);
        if (selectedChildUserID == childUserID) {
            childExists = true;
            break;
        }
    }

    if (!childExists) {
        cout << "\n\t\t\t\t\tInvalid User ID. Please enter a valid User ID of a child." << endl;
        _getch();
        UpdateBudgetLimits();// retry setting budget limit
        return;
    }

    // Display the selected child's username
    cout << "\nSelected Child: ";
    mysql_data_seek(res, 0);  // reset the result set to the beginning

    while (row = mysql_fetch_row(res)) {
        int childUserID = stoi(row[0]);
        if (selectedChildUserID == childUserID) {
            cout << row[1] << endl;
            break;
        }
    }

    // Display the list of budgets for the selected child
    string select_child_budgets_query = "\nSELECT budgetID, budgetName FROM budget";
    const char* q_child_budgets = select_child_budgets_query.c_str();
    qstate = mysql_query(conn, q_child_budgets);

    if (!qstate) {
        res = mysql_store_result(conn);
        cout << setfill('-') << setw(41) << "" << setfill(' ') << endl;
        cout << "| BudgetID" << "\t       | " << left << setw(15) << "Budget Name" << left << setw(15) << "|" << endl;
        cout << setfill('-') << setw(41) << "" << setfill(' ') << endl;

        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string BudgetName = row[1];
            cout << "| " << left << setw(20) << budgetID << " | " << left << setw(15) << BudgetName << "|" << endl;
        }
        cout << setfill('-') << setw(41) << "" << setfill(' ') << endl;
        cout << endl;
    }
    else {
        cout << "Error fetching child's budget data from 'budgetlimits' and 'budget' tables. Query Execution Problem!" << mysql_errno(conn) << endl;
        return;  // exit function if there's an error
    }

    int selectedBudgetID;

    cout << "\nEnter Budget ID for setting budget limit: ";
    cin >> selectedBudgetID;

    // Validate if the entered budget ID exists for the selected child
    bool budgetExists = false;
    mysql_data_seek(res, 0);  // reset the result set to the beginning

    while (row = mysql_fetch_row(res)) {
        int budgetID = stoi(row[0]);
        if (selectedBudgetID == budgetID) {
            budgetExists = true;
            break;
        }
    }

    if (!budgetExists) {
        cout << "\nInvalid Budget ID. Please enter a valid Budget ID for the selected child." << endl;
        _getch();
        UpdateBudgetLimits();  // retry setting budget limit
        return;
    }

    cout << "\nEnter Budget Limit for the selected budget: $";
    cin >> budgetLimit;

    // Update the budget limit in the 'budgetlimits' table
    string update_budget_limit_query = "UPDATE budgetlimits SET budgetLim = '" + to_string(budgetLimit) + "' WHERE userID = '" + to_string(selectedChildUserID) + "' AND budgetID = '" + to_string(selectedBudgetID) + "'";
    const char* q_update_budget_limit = update_budget_limit_query.c_str();
    qstate = mysql_query(conn, q_update_budget_limit);

    if (!qstate) {
        cout << "\nBudget limit for Budget ID " << selectedBudgetID << " (User ID " << selectedChildUserID << ") updated successfully." << endl;
    }
    else {
        cout << "\n\t\t\t\t\tError updating budget limit. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();
    ParentBudget();  // Or any menu function you want to return to
}

void AddBudget() {
    system("cls");

    string budgetName;
    char choose;
    char pilihan;

    cout << "\n\t\t\t\t\t\t\t\t----- Insert New Budget -----" << endl;

    cin.ignore(1, '\n');

    cout << "\n\t\t\t\t\t\t\tBudget Name: ";
    getline(cin, budgetName);


    cout << "\n\t\t\t\t\t\t\tEnter 'Y' to confirm your action : ";
    cin >> pilihan;

    if (pilihan == 'y' || pilihan == 'Y') {
        string insert_budget_query = "INSERT INTO budget (budgetName) VALUES ('" + budgetName + "')";
        const char* q_budget = insert_budget_query.c_str();
        qstate = mysql_query(conn, q_budget);

        if (!qstate) {
            cout << "Budget is successfully added to the 'budget' table." << endl;
        }
        else {
            cout << "Error inserting into 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
        }

        cout << "Press 'Y' to confirm your action : ";
        cin >> choose;

        if (choose == 'y' || choose == 'Y') {
            AddBudget();
        }
        else {
            EditBudgets();
        }
    }
    else {
        EditBudgets();
    }
}

void DeleteBudget() {
    system("cls");

    // Assuming you have a budget table with a budgetID field
    int budgetID;

    // Display a list of budgets to choose from
    viewbudgetOnly();

    cout << "Please enter the ID of the budget you want to delete: ";
    cin >> budgetID;

    // Validate the budget ID (you may add more validation logic based on your requirements)
    if (budgetID <= 0) {
        cout << "Invalid budget ID. Please enter a valid budget ID." << endl;
        _getch();
        DeleteBudget(); // Retry the function
        return;
    }

    // Start a transaction to ensure atomicity
    mysql_autocommit(conn, 0);

    // Construct and execute the delete query for expenses related to the budget
    string delete_expenses_query = "DELETE FROM expenses WHERE budgetID = '" + to_string(budgetID) + "'";
    const char* q_delete_expenses = delete_expenses_query.c_str();

    qstate = mysql_query(conn, q_delete_expenses);

    if (qstate) {
        cout << "Error deleting expenses. Query Execution Problem!" << mysql_errno(conn) << endl;
        mysql_rollback(conn);
        mysql_autocommit(conn, 1);
        _getch();
        EditBudgets(); // Redirect to the main menu or any other menu you desire
        return;
    }

    // Construct and execute the delete query for income related to the budget
    string delete_income_query = "DELETE FROM income WHERE budgetID = '" + to_string(budgetID) + "'";
    const char* q_delete_income = delete_income_query.c_str();

    qstate = mysql_query(conn, q_delete_income);

    if (qstate) {
        cout << "Error deleting income. Query Execution Problem!" << mysql_errno(conn) << endl;
        mysql_rollback(conn);
        mysql_autocommit(conn, 1);
        _getch();
        EditBudgets(); // Redirect to the main menu or any other menu you desire
        return;
    }

    // Construct and execute the delete query for the budget
    string delete_budget_query = "DELETE FROM budget WHERE budgetID = '" + to_string(budgetID) + "'";
    const char* q_delete_budget = delete_budget_query.c_str();

    qstate = mysql_query(conn, q_delete_budget);

    if (!qstate) {
        cout << "\n\nBudget with ID " << budgetID << " and related data have been successfully deleted." << endl;
        // Commit the transaction
        mysql_commit(conn);
    }
    else {
        cout << "Error deleting budget. Query Execution Problem!" << mysql_errno(conn) << endl;
        // Rollback the transaction
        mysql_rollback(conn);
    }

    // Reset autocommit for future queries
    mysql_autocommit(conn, 1);

    _getch();
    // Redirect to the main menu or any other menu you desire
    EditBudgets();
}



void ViewChildBudget()
{
    system("cls");
    int userID;
    ViewAllUsers();

    cout << "Insert Child ID : ";
    cin >> userID;

    string select_budget_query = "SELECT budgetID, budgetName "
        "FROM budget "
        "WHERE budgetID IN (SELECT DISTINCT b.budgetID "
        "                  FROM budget b "
        "                           LEFT JOIN expenses e ON b.budgetID = e.budgetID "
        "                           LEFT JOIN income i ON b.budgetID = i.budgetID "
        "                  WHERE (e.userID = '" + to_string(userID) + "' OR i.userID = '" + to_string(userID) + "')) "
        "GROUP BY budgetID";

    const char* q_budget = select_budget_query.c_str();
    qstate = mysql_query(conn, q_budget);

    if (!qstate) {
        res = mysql_store_result(conn);

        cout << "-------------------------------------------------\n";
        cout << std::setw(15) << std::left << "|Budget ID" << "| Budget Name" << "\t" << "| Amount\t|" << endl;
        cout << "-------------------------------------------------\n";

        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string budgetName = row[1];

            // Calculate total expenses for the specified month
            string total_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) "
                "FROM expenses "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND userID = '" + to_string(userID) + "'";
            const char* q_total_expenses = total_expenses_query.c_str();
            qstate = mysql_query(conn, q_total_expenses);
            MYSQL_RES* res_expenses = mysql_store_result(conn);
            MYSQL_ROW row_expenses = mysql_fetch_row(res_expenses);
            double totalExpenses = stod(row_expenses[0]);

            // Calculate total income for the specified month
            string total_income_query = "SELECT IFNULL(SUM(incomeAmount), 0) "
                "FROM income "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND userID = '" + to_string(userID) + "'";
            const char* q_total_income = total_income_query.c_str();
            qstate = mysql_query(conn, q_total_income);
            MYSQL_RES* res_income = mysql_store_result(conn);
            MYSQL_ROW row_income = mysql_fetch_row(res_income);
            double totalIncome = stod(row_income[0]);

            // Calculate the total amount
            double totalAmount = totalIncome - totalExpenses;

            cout << std::setw(15) << std::left << budgetID << "| " << budgetName << "\t| " << std::setw(14) << std::left << totalAmount << "|" << endl;

            // Free the result sets
            mysql_free_result(res_income);
            mysql_free_result(res_expenses);
        }

        // Free the result set for the main query
        mysql_free_result(res);

        cout << "-------------------------------------------------\n";
    }
    else {
        cout << "Error fetching data from 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    
    _getch();
    ParentBudget();
}




void RequestRespond() {
    system("cls");

    cout << "\n----- View Money Requests -----\n" << endl;

    // Select all money requests
    string select_requests_query =  "SELECT requestID, user.username, reqAmount, reqReason, reqStatus "  
                                    "FROM request "
                                    "JOIN user ON request.userID = user.userID";
    const char* q_requests = select_requests_query.c_str();
    qstate = mysql_query(conn, q_requests);

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) > 0) {
            cout << "-------------------------------------------------------------------------------------------------------------------\n";
            cout << std::setw(15) << std::left << "| Request ID" <<" | Username" << "\t| Amount\t | " << "Reason\t\t\t\t\t" << "      | Status\t  |" << endl;
            cout << "-------------------------------------------------------------------------------------------------------------------\n";

            while (row = mysql_fetch_row(res)) {
                int requestID = stoi(row[0]);
                string username = row[1];
                double reqAmount = stod(row[2]);
                string reqReason = row[3];
                string reqStatus = row[4];

                cout << "|" << std::setw(15) << std::left << requestID << "| " << std::setw(13) << std::left << username << " | $" << std::setw(13) << std::left << reqAmount << " | " << std::setw(50) << std::left << reqReason << " | " << std::setw(10) << std::left << reqStatus << "|" << endl;
            }
            
            cout << "-------------------------------------------------------------------------------------------------------------------\n";

            // Respond to a money request
            RespondToRequest();

        }
        else {
            cout << "No money requests found." << endl;
        }
    }
    else {
        cout << "Error fetching data from 'request' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();
    ParentBudget(); // Or any menu function you want to return to
}

void RespondToRequest() {
    int requestID;
    char response;

    cout << "\nEnter the Request ID to respond: ";
    cin >> requestID;

    // Check if the requestID exists before responding
    string check_request_query = "SELECT * FROM request WHERE requestID = '" + to_string(requestID) + "'";
    const char* q_check_request = check_request_query.c_str();
    qstate = mysql_query(conn, q_check_request);

    if (!qstate) {
        res = mysql_store_result(conn);

        // Check if the requestID exists in the 'request' table
        if (mysql_num_rows(res) == 1) {
            cout << "Press 'A' to approve or 'D' to deny the request: ";
            cin >> response;

            if (response == 'A' || response == 'a') {
                // Approve the request
                ApprovedBudget(requestID);
                string update_status_query = "UPDATE request SET reqStatus = 'approved' WHERE requestID = '" + to_string(requestID) + "'";
                const char* q_update_status = update_status_query.c_str();
                qstate = mysql_query(conn, q_update_status);
            }
            else if (response == 'D' || response == 'd') {
                // Deny the request
                string update_status_query = "UPDATE request SET reqStatus = 'rejected' WHERE requestID = '" + to_string(requestID) + "'";
                const char* q_update_status = update_status_query.c_str();
                qstate = mysql_query(conn, q_update_status);

                if (!qstate) {
                    cout << "Request successfully rejected." << endl;
                }
                else {
                    cout << "Error denying the request. Query Execution Problem!" << mysql_errno(conn) << endl;
                }

            }
            else {
                cout << "Invalid response. Please enter 'A' to approve or 'D' to deny." << endl;
            }
        }
        else {
            cout << "Request ID not found." << endl;
        }
    }
    else {
        cout << "Error checking request. Query Execution Problem!" << mysql_errno(conn) << endl;
    }
}

void ApprovedBudget(int requestID) {
    // Retrieve the information for the approved request
    string get_request_info_query = "SELECT userID, reqAmount FROM request WHERE requestID = '" + to_string(requestID) + "'";
    const char* q_get_request_info = get_request_info_query.c_str();
    qstate = mysql_query(conn, q_get_request_info);

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) == 1) {
            row = mysql_fetch_row(res);
            int userID = stoi(row[0]);
            double reqAmount = stod(row[1]);

            // Assuming you have a function to add income, you can call it here
            // For example, if you have a function named AddIncome, you can do:
            AddIncomeReq(userID, reqAmount);

            // Update the request status to 'Allocated'
            UpdateRequestStatus(requestID);
        }
        else {
            cout << "Error retrieving request information." << endl;
        }
    }
    else {
        cout << "Error getting request information. Query Execution Problem!" << mysql_errno(conn) << endl;
    }
}

void UpdateRequestStatus(int requestID) {
    // Update the status of the money request
    string update_request_query = "UPDATE request SET reqStatus = 'rejected' WHERE requestID = '" + to_string(requestID) + "'";
    const char* q_update_request = update_request_query.c_str();
    qstate = mysql_query(conn, q_update_request);

    if (!qstate) {
        cout << "Request successfully approved." << endl;
    }
    else {
        cout << "Error updating request status. Query Execution Problem!" << mysql_errno(conn) << endl;
    }
}


void AddIncomeReq(int userID, double reqAmount) {
    // Display available budgetIDs for the user
    DisplayBudgets(userID);

    int budgetID;
    cout << "Enter the Budget ID to allocate the income: ";
    cin >> budgetID;

    // Insert income into 'incomes' table
    string insert_income_query = "INSERT INTO income (userID, budgetID, incomeAmount) VALUES ('" +
        to_string(userID) + "', '" +
        to_string(budgetID) + "', '" +
        to_string(reqAmount) + "')";
    const char* q_insert_income = insert_income_query.c_str();
    qstate = mysql_query(conn, q_insert_income);

    if (qstate) {
        cout << "Error adding income. Query Execution Problem!" << mysql_errno(conn) << endl;
    }
    else {
        cout << "Income added successfully to Budget ID " << budgetID << "." << endl;
    }
}

void DisplayBudgets(int userID) {
    system("cls");

    cout << "Current Child Budget List" << endl;

    string select_budget_query = "SELECT budgetID, budgetName "
        "FROM budget "
        "WHERE budgetID IN (SELECT DISTINCT b.budgetID "
        "                  FROM budget b "
        "                           LEFT JOIN expenses e ON b.budgetID = e.budgetID "
        "                           LEFT JOIN income i ON b.budgetID = i.budgetID "
        "                  WHERE (e.userID = '" + to_string(userID) + "' OR i.userID = '" + to_string(userID) + "')) "
        "GROUP BY budgetID";

    const char* q_budget = select_budget_query.c_str();
    qstate = mysql_query(conn, q_budget);

    if (!qstate) {
        res = mysql_store_result(conn);

        cout << "-------------------------------------------------\n";
        cout << std::setw(15) << std::left << "|Budget ID" << "| Budget Name" << "\t" << "| Amount\t|" << endl;
        cout << "-------------------------------------------------\n";

        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string budgetName = row[1];

            // Calculate total expenses for the specified month
            string total_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) "
                "FROM expenses "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND userID = '" + to_string(userID) + "'";
            const char* q_total_expenses = total_expenses_query.c_str();
            qstate = mysql_query(conn, q_total_expenses);
            MYSQL_RES* res_expenses = mysql_store_result(conn);
            MYSQL_ROW row_expenses = mysql_fetch_row(res_expenses);
            double totalExpenses = stod(row_expenses[0]);

            // Calculate total income for the specified month
            string total_income_query = "SELECT IFNULL(SUM(incomeAmount), 0) "
                "FROM income "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND userID = '" + to_string(userID) + "'";
            const char* q_total_income = total_income_query.c_str();
            qstate = mysql_query(conn, q_total_income);
            MYSQL_RES* res_income = mysql_store_result(conn);
            MYSQL_ROW row_income = mysql_fetch_row(res_income);
            double totalIncome = stod(row_income[0]);

            // Calculate the total amount
            double totalAmount = totalIncome - totalExpenses;

            cout << std::setw(15) << std::left << budgetID << "| " << budgetName << "\t| " << totalAmount << "\t\t|" << endl;

            // Free the result sets
            mysql_free_result(res_income);
            mysql_free_result(res_expenses);
        }

        // Free the result set for the main query
        mysql_free_result(res);

        cout << "-------------------------------------------------\n";
    }
    else {
        cout << "Error fetching data from 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();
}


void ChildAccount() {
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t----- CHILDREN ACCOUNT -----\n" << endl;
    cout << "\t\t\t\t\t\t\t\t1. Register Account" << endl;
    cout << "\t\t\t\t\t\t\t\t2. View Account" << endl;
    cout << "\t\t\t\t\t\t\t\t3. Delete Account" << endl;\
    cout << "\t\t\t\t\t\t\t\t4. Exit" << endl;
    cout << "\n\t\t\t\t\t\t\t\tPlease enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        Register();
        break;
    case 2:
        ViewAllUsers();
        ChildAccount();
        break;
    case 3:
        DeleteUser();
        break;
    case 4:
        ParentBudget();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        ChildAccount();
    }
}

void Register()
{
    system("cls");
    string username, password;

    cout << "\n\t\t\t\t\t\t----- Child Registration -----\n" << endl;
    cout << "\t\t\t\t\t\tEnter Child Name: ";
    cin >> ws;  // Consume any leading whitespace
    getline(cin, username);

    cout << "\t\t\t\t\t\tEnter Password: ";
    getline(cin, password);

    string checkUser_query = "select * from user where username = '" + username + "'";
    const char* cu = checkUser_query.c_str();
    qstate = mysql_query(conn, cu);

    if (!qstate)
    {
        res = mysql_store_result(conn);
        if (res->row_count == 1)
        {
            cout << "Username already exist. Press Enter to Try Again...";
            _getch();
            Register();
        }
        else
        {
            string insertUser_query = "insert into user (username, password) values ('" + username + "', '" + password + "')";
            const char* q = insertUser_query.c_str();
            qstate = mysql_query(conn, q);

            if (!qstate)
            {
                SetBudgetLimits(username);
            }
            else
            {
                cout << "Query Execution Problem!" << mysql_errno(conn) << endl;
            }
        }
    }
    else
    {
        cout << "Query Execution Problem!" << mysql_errno(conn) << endl;
    }
    _getch();
    ChildAccount();

} // 

void SetBudgetLimits(string username) {
    // Get the user ID based on the provided username
    int userID = GetUserID(username);

    // Display the list of available budgets
    string select_budgets_query = "SELECT budgetID, budgetName FROM budget";
    const char* q_budgets = select_budgets_query.c_str();
    qstate = mysql_query(conn, q_budgets);

    if (!qstate) {
        res = mysql_store_result(conn);

        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string budgetName = row[1];

            // Prompt the user to enter the budget limit
            double budgetLimit;
            cout << "Enter the budget limit for " << budgetName << " (Budget ID: " << budgetID << "): ";
            cin >> budgetLimit;

            // Insert the budget limit into the 'budget_limits' table
            string insert_limit_query = "INSERT INTO budgetLimits (budgetID, userID, budgetLim) VALUES ('" + to_string(budgetID) + "', '" + to_string(userID) + "', '" + to_string(budgetLimit) + "')";
            const char* q_insert_limit = insert_limit_query.c_str();
            qstate = mysql_query(conn, q_insert_limit);

            if (qstate) {
                cout << "Error inserting budget limit for Budget ID " << budgetID << ". Query Execution Problem!" << mysql_errno(conn) << endl;
                return;  // exit function if there's an error
            }
        }

        cout << "Budget limits have been successfully set." << endl;
    }
    else {
        cout << "Error fetching data from 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }
}

int GetUserID(string username) {
    // Query to get the user ID based on the provided username
    string select_user_query = "SELECT userID FROM user WHERE username = '" + username + "'";
    const char* q_user = select_user_query.c_str();
    qstate = mysql_query(conn, q_user);

    if (!qstate) {
        res = mysql_store_result(conn);

        if (row = mysql_fetch_row(res)) {
            return stoi(row[0]);
        }
        else {
            cout << "User not found with username: " << username << endl;
            return -1;  // Return -1 to indicate an error
        }
    }
    else {
        cout << "Error fetching data from 'user' table. Query Execution Problem!" << mysql_errno(conn) << endl;
        return -1;  // Return -1 to indicate an error
    }
}

void ViewAllUsers() {
    system("cls");

    cout << "\n----- View All Users -----\n" << endl;

    // Select all users
    string select_users_query = "SELECT userID, username FROM user";
    const char* q_users = select_users_query.c_str();
    qstate = mysql_query(conn, q_users);

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) > 0) {
            cout << "---------------------------------\n";
            cout << std::setw(15) << std::left << "| User ID" << std::setw(15) << std::left << "| Username" << "  |" << endl;
            cout << "---------------------------------\n";

            while (row = mysql_fetch_row(res)) {
                int userID = stoi(row[0]);
                string username = row[1];

                cout << "| " << std::setw(13) << std::left << userID << "| " << std::setw(11) << std::left << username << "\t|" << endl;
            }

            cout << "---------------------------------\n";
        }
        else {
            cout << "No users found." << endl;
        }
    }
    else {
        cout << "Error fetching data from 'user' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();

}

void DeleteUser() {
    system("cls");

    // Assuming you have a user table with a userID field
    int userID;

    // Display a list of users to choose from
    ViewAllUsers();

    cout << "Please enter the ID of the user you want to delete: ";
    cin >> userID;

    // Validate the user ID (you may add more validation logic based on your requirements)
    if (userID <= 0) {
        cout << "Invalid user ID. Please enter a valid user ID." << endl;
        _getch();
        ChildAccount(); // Retry the function
        return;
    }

    // Start a transaction to ensure atomicity
    mysql_autocommit(conn, 0);

    // Construct and execute the delete query for expenses
    string delete_expenses_query = "DELETE FROM expenses WHERE userID = '" + to_string(userID) + "'";
    const char* q_delete_expenses = delete_expenses_query.c_str();

    qstate = mysql_query(conn, q_delete_expenses);

    if (qstate) {
        cout << "Error deleting expenses. Query Execution Problem!" << mysql_errno(conn) << endl;
        mysql_rollback(conn);
        mysql_autocommit(conn, 1);
        _getch();
        ChildAccount(); // Redirect to the main menu or any other menu you desire
        return;
    }

    // Construct and execute the delete query for income
    string delete_income_query = "DELETE FROM income WHERE userID = '" + to_string(userID) + "'";
    const char* q_delete_income = delete_income_query.c_str();

    qstate = mysql_query(conn, q_delete_income);

    if (qstate) {
        cout << "Error deleting income. Query Execution Problem!" << mysql_errno(conn) << endl;
        mysql_rollback(conn);
        mysql_autocommit(conn, 1);
        _getch();
        ChildAccount(); // Redirect to the main menu or any other menu you desire
        return;
    }

    // Construct and execute the delete query for budgetlimits
    string delete_budgetlimits_query = "DELETE FROM budgetlimits WHERE userID = '" + to_string(userID) + "'";
    const char* q_delete_budgetlimits = delete_budgetlimits_query.c_str();

    qstate = mysql_query(conn, q_delete_budgetlimits);

    if (qstate) {
        cout << "Error deleting budgetlimits. Query Execution Problem!" << mysql_errno(conn) << endl;
        mysql_rollback(conn);
        mysql_autocommit(conn, 1);
        _getch();
        ChildAccount(); // Redirect to the main menu or any other menu you desire
        return;
    }

    // Construct and execute the delete query for requests
    string delete_requests_query = "DELETE FROM request WHERE userID = '" + to_string(userID) + "'";
    const char* q_delete_requests = delete_requests_query.c_str();

    qstate = mysql_query(conn, q_delete_requests);

    if (qstate) {
        cout << "Error deleting requests. Query Execution Problem!" << mysql_errno(conn) << endl;
        mysql_rollback(conn);
        mysql_autocommit(conn, 1);
        _getch();
        ChildAccount(); // Redirect to the main menu or any other menu you desire
        return;
    }

    // Construct and execute the delete query for the user
    string delete_user_query = "DELETE FROM user WHERE userID = '" + to_string(userID) + "'";
    const char* q_delete_user = delete_user_query.c_str();

    qstate = mysql_query(conn, q_delete_user);

    if (!qstate) {
        cout << "\nUser with ID " << userID << " and related data have been successfully deleted." << endl;
        // Commit the transaction
        mysql_commit(conn);
    }
    else {
        cout << "Error deleting user. Query Execution Problem!" << mysql_errno(conn) << endl;
        // Rollback the transaction
        mysql_rollback(conn);
    }

    // Reset autocommit for future queries
    mysql_autocommit(conn, 1);

    _getch();
    // Redirect to the main menu or any other menu you desire
    ChildAccount();
}


void ParentReport() {
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t------ PARENT MENU ------\n" << endl;
    cout << "\t\t\t\t\t\t\t\t1. Children Monthly Budget" << endl;
    cout << "\t\t\t\t\t\t\t\t2. Children Expense Trend" << endl;
    cout << "\t\t\t\t\t\t\t\t3. Exit" << endl;
    cout << "\n\t\t\t\t\t\t\t\tPlease enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        MonthBudgetParent();
        break;
    case 2:
        ExpenseReportParent();
        break;
    case 3:
        ParentBudget();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        ParentReport();
    }
}

void MonthBudgetParent() {
    int userID;
    ViewAllUsers();
    cout << "Please insert Child Budget ID : ";
    cin >> userID;

    system("cls");
    int month;
    cout << "\nEnter the month (1-12): ";
    cin >> month;
    cout << endl << endl;

    string select_budget_query = "SELECT budgetID, budgetName "
        "FROM budget "
        "GROUP BY budgetID";

    const char* q_budget = select_budget_query.c_str();
    qstate = mysql_query(conn, q_budget);

    if (!qstate) {
        res = mysql_store_result(conn);

        cout << "-----------------------------------------------------\n";
        cout << std::setw(15) << std::left << "Budget ID" << std::setw(17) << std::left << "| Budget Name" << std::setw(19) << std::left << "| Amount for Month " << month << "|" << endl;
        cout << "-----------------------------------------------------\n";

        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string budgetName = row[1];

            // Calculate total expenses for the specified month
            string total_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) "
                "FROM expenses "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND MONTH(ExpensesDate) = '" + to_string(month) + "'";
            "AND userID = '" + to_string(userID) + "'";
            const char* q_total_expenses = total_expenses_query.c_str();
            qstate = mysql_query(conn, q_total_expenses);
            MYSQL_RES* res_expenses = mysql_store_result(conn);
            MYSQL_ROW row_expenses = mysql_fetch_row(res_expenses);
            double totalExpenses = stod(row_expenses[0]);

            // Calculate total income for the specified month
            string total_income_query = "SELECT IFNULL(SUM(incomeAmount), 0) "
                "FROM income "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND MONTH(IncomeDate) = '" + to_string(month) + "'";
            "AND userID = '" + to_string(userID) + "'";
            const char* q_total_income = total_income_query.c_str();
            qstate = mysql_query(conn, q_total_income);
            MYSQL_RES* res_income = mysql_store_result(conn);
            MYSQL_ROW row_income = mysql_fetch_row(res_income);
            double totalIncome = stod(row_income[0]);

            // Calculate the total amount for the specified month
            double totalAmount = totalIncome - totalExpenses;

            cout << std::setw(15) << std::left << budgetID << "| " << std::setw(15) << std::left << budgetName << "| " << std::setw(17) << std::left << totalAmount << " |" << endl;

            // Free the result sets
            mysql_free_result(res_income);
            mysql_free_result(res_expenses);
        }

        // Free the result set for the main query
        mysql_free_result(res);

        cout << "-----------------------------------------------------\n";
    }
    else {
        cout << "Error fetching data from 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();
    ParentReport();
}

void ExpenseReportParent() {
    system("cls");

    ViewAllUsers();
    int userID;
    cout << "Please insert Child Budget ID : ";
    cin >> userID;

    // Get the budget ID from the user
    int budgetID;
    cout << "\ntEnter Budget ID: ";
    cin >> budgetID;
    cout << endl << endl;

    cout << "Expense Report for Budget ID " << budgetID << " (Past 5 Months)\n";
    cout << "\n-------------------------------------\n";
    cout << std::setw(20) << std::left << "| Month" << std::setw(15) << std::left << "| Total Expenses" << "|" << endl;
    cout << "-------------------------------------\n";

    // Get the current month and year
    std::time_t now = std::time(0);
    std::tm* currentDate = std::localtime(&now);
    int currentMonth = currentDate->tm_mon + 1; // Months are zero-based, so add 1
    int currentYear = currentDate->tm_year + 1900; // Years since 1900

    // Iterate over the past 5 months
    for (int i = 0; i < 5; ++i) {
        // Calculate the month and year for the current iteration
        int reportMonth = (currentMonth - i - 1 + 12) % 12 + 1; // Subtract 1 before modulo to handle the wrap-around
        int reportYear = currentYear;
        if (currentMonth - i <= 0) {
            reportYear--; // Decrement the year if the calculated month is in the previous year
        }

        // Calculate total expenses for the specified month
        string total_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) "
            "FROM expenses "
            "WHERE budgetID = '" + to_string(budgetID) + "' "
            "AND MONTH(ExpensesDate) = '" + to_string(reportMonth) + "' "
            "AND YEAR(ExpensesDate) = '" + to_string(reportYear) + "' "
            "AND userID = '" + to_string(userID) + "'";
        const char* q_total_expenses = total_expenses_query.c_str();
        qstate = mysql_query(conn, q_total_expenses);
        MYSQL_RES* res_expenses = mysql_store_result(conn);
        MYSQL_ROW row_expenses = mysql_fetch_row(res_expenses);
        double totalExpenses = stod(row_expenses[0]);

        // Display the results
        cout << "| " << std::setw(18) << std::left << MonthToString(reportMonth, reportYear) << "| " << std::setw(14) << std::left << totalExpenses << "|" << endl;

        // Free the result set for the current iteration
        mysql_free_result(res_expenses);
    }

    cout << "-------------------------------------\n";

    _getch();
    ParentReport();
}


void viewbudgetOnly() {

    // Display the list of budgets in table form
    string select_budgets_query = "SELECT budgetID, budgetName FROM budget";
    const char* q_budgets = select_budgets_query.c_str();
    qstate = mysql_query(conn, q_budgets);

    if (!qstate) {
        res = mysql_store_result(conn);

        // Display table header
        cout << setfill('-') << setw(41) << "-" << setfill(' ') << endl;
        cout << "| Budget ID" << "\t | " << "Budget Name" << "\t\t|" << endl;
        cout << setfill('-') << setw(41) << "-" << setfill(' ') << endl;

        // Display table rows
        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string budgetName = row[1];

            cout << "| " << setw(15) << left << budgetID << "| " << setw(21) << left << budgetName << "|" << endl;
        }
        cout << setfill('-') << setw(41) << "-" << setfill(' ') << endl;
        cout << endl;
    }
    else {
        cout << "\nError fetching data from 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }
}


//Child Function
void MainMenu() {
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t----- CHILDREN MENU -----\n" << endl;\
    cout << "\t\t\t\t\t\t\t\t1. Do Transaction" << endl;
    cout << "\t\t\t\t\t\t\t\t2. Money Request" << endl;
    cout << "\t\t\t\t\t\t\t\t3. Report Menu" << endl;
    cout << "\t\t\t\t\t\t\t\t4. Exit" << endl;
    cout << "\n\t\t\t\t\t\t\t\tPlease enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        Transaction();
        break;
    case 2:
        RequestChild();
        break;
    case 3:
        BudgetMenu();
        break;
    case 4:
        main();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        MainMenu();
        break;
    }
}


void Transaction() {
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t----- TRANSACTION MENU -----\n" << endl; \
    cout << "\t\t\t\t\t\t\t\t1. Expenses" << endl;
    cout << "\t\t\t\t\t\t\t\t2. Incomes" << endl;
    cout << "\t\t\t\t\t\t\t\t3. Exit" << endl;
    cout << "\n\t\t\t\t\t\t\t\tPlease enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        AddExpenses();
        break;
    case 2:
        AddIncome();
        break;
    case 3:
        MainMenu();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        Transaction();
        break;
    }
}

void AddExpenses() {
    system("cls");
    double expensesAmount;
    string  budgetID;
    char choose;

    cout << "\n----- Add New Expense -----\n" << endl;

    viewbudgetOnly();

    while (true) {

        cout << "\nExpenses Amount: ";
        cin >> expensesAmount;


        if (cin.fail() || expensesAmount <= 0) {
            cout << "Please enter a valid numeric value for Expense Amount." << endl;

            // Clear the input buffer
            cin.clear();
            cin.ignore(MAX_STREAMSIZE, '\n');
        }
        else {
            // Valid input, break out of the loop
            break;
        }
    }
    cin.ignore(1, '\n');

    cout << "\nEnter Budget ID for the Expense: ";
    getline(cin, budgetID);

    // Add the selected budgetID and expenseAmount to the expenses table
    string insert_expense_query = "INSERT INTO expenses (expensesAmount, budgetID, userID) VALUES ('" + to_string(expensesAmount) + "', '" + budgetID + "', '" + to_string(loggedInUserID) + "')";
    const char* q_expense = insert_expense_query.c_str();
    qstate = mysql_query(conn, q_expense);

    if (!qstate) {
        cout << "\nExpense is successfully added to the 'expenses' table." << endl;

        // Display the final available budget amount after the transaction
        string select_final_income_query = "SELECT IFNULL(SUM(incomeAmount), 0) FROM income WHERE userID = '" + to_string(loggedInUserID) + "' AND budgetID = '" + budgetID + "'";
        const char* q_final_income = select_final_income_query.c_str();

        MYSQL_RES* res_final_income;  // Declare these two variables locally
        MYSQL_ROW row_final_income;

        if (mysql_query(conn, q_final_income) == 0) {
            res_final_income = mysql_store_result(conn);
            row_final_income = mysql_fetch_row(res_final_income);

            double finalIncomeAmount = 0.0;

            if (row_final_income) {
                finalIncomeAmount = row_final_income[0] ? stod(row_final_income[0]) : 0.0;
            }

            // Calculate the sum of expenses for the specified budgetID
            string select_final_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) FROM expenses WHERE userID = '" + to_string(loggedInUserID) + "' AND budgetID = '" + budgetID + "'";
            const char* q_final_expenses = select_final_expenses_query.c_str();

            MYSQL_RES* res_final_expenses;  // Declare these two variables locally
            MYSQL_ROW row_final_expenses;

            if (mysql_query(conn, q_final_expenses) == 0) {
                res_final_expenses = mysql_store_result(conn);
                row_final_expenses = mysql_fetch_row(res_final_expenses);

                double finalExpensesAmount = 0.0;

                if (row_final_expenses) {
                    finalExpensesAmount = row_final_expenses[0] ? stod(row_final_expenses[0]) : 0.0;

                    double finalBudgetAmount = finalIncomeAmount - finalExpensesAmount;
                    cout << "\nFinal Available Budget Amount for Budget ID " << budgetID << ": " << finalBudgetAmount << endl;

                    // Fetch the budget limit after the expenses are added
                    string check_budget_limit_query = "SELECT budgetLim FROM budgetlimits WHERE userID = '" + to_string(loggedInUserID) + "' AND budgetID = '" + budgetID + "'";
                    const char* q_budgetlimits = check_budget_limit_query.c_str();
                    qstate = mysql_query(conn, q_budgetlimits);

                    if (!qstate) {
                        MYSQL_RES* res_budget_limits = mysql_store_result(conn);
                        MYSQL_ROW row_budget_limits = mysql_fetch_row(res_budget_limits);

                        if (row_budget_limits) {
                            int budgetLim = stoi(row_budget_limits[0]);

                            if (finalBudgetAmount < budgetLim) {
                                cout << "\nWarning: Your remaining budget is lower than the specified budget limit! ! !" << endl;
                            }

                            // Free the result set for budget limits
                            mysql_free_result(res_budget_limits);
                        }
                        else {
                            cout << "\nError fetching budget limit. Query Execution Problem!" << mysql_errno(conn) << endl;
                        }
                    }
                    else {
                        cout << "\nError fetching budget limit. Query Execution Problem!" << mysql_errno(conn) << endl;
                    }

                    // Free the result sets
                    mysql_free_result(res_final_income);
                    mysql_free_result(res_final_expenses);
                }
                else {
                    cout << "\nError fetching final expenses amount. Query Execution Problem!" << mysql_errno(conn) << endl;
                }
            }
            else {
                cout << "\nError fetching final expenses amount. Query Execution Problem!" << mysql_errno(conn) << endl;
            }
        }
        else {
            cout << "\nError fetching final income amount. Query Execution Problem!" << mysql_errno(conn) << endl;
        }
    }
    else {
        cout << "\nError inserting into 'expenses' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    if (!qstate) {
        res = mysql_store_result(conn);
    }
    cout << "Do you want to add another Expenses? (y/n): ";
    cin >> choose;

    if (choose == 'y' || choose == 'Y') {
        AddExpenses();
    }
    else {
        Transaction();
    }
}

void AddIncome() {
    system("cls");
    double incomeAmount;
    string budgetID;
    char choose;

    cout << "\n----- Add New Income -----\n" << endl;

    // Display the list of budgets in table form
    viewbudgetOnly();
    
    while (true) {

        cout << "\nIncome Amount: ";
        cin >> incomeAmount;


        if (cin.fail() || incomeAmount <= 0) {
            cout << "Please enter a valid numeric value for Income Amount." << endl;

            // Clear the input buffer
            cin.clear();
            cin.ignore(MAX_STREAMSIZE, '\n');
        }
        else {
            // Valid input, break out of the loop
            break;
        }
    }
    cin.ignore(1, '\n');
    
    cout << "\nEnter Budget ID for the Income: ";
    getline(cin, budgetID);

    // Add the selected budgetID to the income table
    string insert_income_query = "INSERT INTO income (incomeAmount, budgetID, userID) VALUES ('" + to_string(incomeAmount) + "', '" + budgetID + "', '" + to_string(loggedInUserID) + "')";
    const char* q_income = insert_income_query.c_str();
    qstate = mysql_query(conn, q_income);

    if (!qstate) {
        cout << "Income is successfully added to the 'income' table." << endl;
    }
    else {
        cout << "Error inserting into 'income' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    cout << "Do you want to add another income? (y/n): ";
    cin >> choose;

    if (choose == 'y' || choose == 'Y') {
        AddIncome();
    }
    else {
        Transaction();
    }
}


void RequestChild() {
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t----- REQUEST MENU -----\n" << endl; \
    cout << "\t\t\t\t\t\t\t\t1. Make a request" << endl;
    cout << "\t\t\t\t\t\t\t\t2. View Requests" << endl;
    cout << "\t\t\t\t\t\t\t\t3. Exit" << endl;
    cout << "\n\t\t\t\t\t\t\t\tPlease enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        MakeRequest();
        break;
    case 2:
        ViewRequested();
        break;
    case 3:
        MainMenu();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        RequestChild();
        break;
    }
}

void ViewRequested() {
    system("cls");

    cout << "\n\t\t\t\t\t----- View Request Status -----\n" << endl;

    // Select all money requests for the given user
    string select_status_query = "SELECT requestID, reqAmount, reqReason, reqStatus "
        "FROM request "
        "WHERE userID = '" + to_string(loggedInUserID) + "'";
    const char* q_status = select_status_query.c_str();
    qstate = mysql_query(conn, q_status);

    if (!qstate) {
        res = mysql_store_result(conn);

        if (mysql_num_rows(res) > 0) {
            cout << "----------------------------------------------------------------------------------------------------------------------\n";
            cout << std::setw(15) << std::left << "| Request ID" << "| Amount\t|" << " Status\t| " << std::setw(75) << std::left << "Reason" <<"|" << endl;
            cout << "----------------------------------------------------------------------------------------------------------------------\n";

            while (row = mysql_fetch_row(res)) {
                int requestID = stoi(row[0]);
                double reqAmount = stod(row[1]);
                string reqReason = row[2];
                string reqStatus = row[3];

                cout <<"| " << std::setw(13) << std::left << requestID << "| $" << reqAmount << "\t| " << reqStatus << " \t| " << std::setw(75) << std::left << reqReason <<"|" << endl;
            }

            cout << "----------------------------------------------------------------------------------------------------------------------\n";
        }
        else {
            cout << "No money requests found for the user." << endl;
        }
    }
    else {
        cout << "Error fetching data from 'request' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();
    RequestChild();
}

void MakeRequest() {
    system("cls");

    double requestAmount;
    string requestReason;
    char confirm;

    cout << "\n----- Money Request -----\n" << endl;

    // Get the amount to request
    cout << "Enter the amount you want to request: $";
    cin >> requestAmount;
    cin.ignore();

    // Get the reason for the request
    cout << "Enter the reason for your money request: ";
    getline(cin, requestReason);

    // Display the request summary
    cout << "\n\nSummary of Money Request :" << endl;
    cout << "Amount Requested : " << requestAmount << endl;
    cout << "Reason : " << requestReason << endl;

    // Confirm the request
    cout << "\nPress 'Y' to confirm your money request: ";
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        // Connect to MySQL
        db_response::ConnectionFunction();

        // Insert the money request into the 'money_requests' table
        string insert_request_query = "INSERT INTO request (reqAmount, reqReason, userID) "
            "VALUES ('" + to_string(requestAmount) + "', '" + requestReason + "', '" + to_string(loggedInUserID) + "')";
        const char* q_request = insert_request_query.c_str();
        qstate = mysql_query(conn, q_request);


        if (!qstate) {
            cout << "\nRequest submitted successfully. " << endl;
        }
        else {
            cout << "\nError submitting request. Query Execution Problem!" << mysql_errno(conn) << endl;
        }
    }
    else {
        cout << "\nRequest canceled." << endl;
    }

        

    _getch();
    MainMenu(); // Or any menu function you want to return to
}



void BudgetMenu()
{
    int choice;
    system("cls");

    cout << "\n\n\t\t\t\t\t\t\t\t----- REPORT MENU -----\n" << endl;
    cout << "\t\t\t\t\t\t\t\t1. View Current List" << endl;
    cout << "\t\t\t\t\t\t\t\t2. View Monthly Budget" << endl;
    cout << "\t\t\t\t\t\t\t\t3. View Expend Trend" << endl;
    cout << "\t\t\t\t\t\t\t\t4. Back to Main Menu" << endl;
    cout << "\n\t\t\t\t\t\t\t\tEnter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        ViewBudget();
        break;
    case 2:
        MonthBudget();
        break;
    case 3:
        ExpenseReport();
        break;
    case 4:
        MainMenu();
        break;
    default:
        cout << "Invalid choice. Please enter a valid option." << endl;
        _getch();
        system("cls");
        BudgetMenu();
        break;
    }
}

void ViewBudget() {
    system("cls");

    cout << "Current Child Budget List" << endl;

    string select_budget_query = "SELECT budgetID, budgetName "
        "FROM budget "
        "WHERE budgetID IN (SELECT DISTINCT b.budgetID "
        "                  FROM budget b "
        "                           LEFT JOIN expenses e ON b.budgetID = e.budgetID "
        "                           LEFT JOIN income i ON b.budgetID = i.budgetID "
        "                  WHERE (e.userID = '" + to_string(loggedInUserID) + "' OR i.userID = '" + to_string(loggedInUserID) + "')) "
        "GROUP BY budgetID";

    const char* q_budget = select_budget_query.c_str();
    qstate = mysql_query(conn, q_budget);

    if (!qstate) {
        res = mysql_store_result(conn);

        cout << "-------------------------------------------------\n";
        cout << std::setw(15) << std::left << "|Budget ID" << "| Budget Name" << "\t" << "| Amount\t|" << endl;
        cout << "-------------------------------------------------\n";

        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string budgetName = row[1];

            // Calculate total expenses for the specified month
            string total_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) "
                "FROM expenses "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND userID = '" + to_string(loggedInUserID) + "'";
            const char* q_total_expenses = total_expenses_query.c_str();
            qstate = mysql_query(conn, q_total_expenses);
            MYSQL_RES* res_expenses = mysql_store_result(conn);
            MYSQL_ROW row_expenses = mysql_fetch_row(res_expenses);
            double totalExpenses = stod(row_expenses[0]);

            // Calculate total income for the specified month
            string total_income_query = "SELECT IFNULL(SUM(incomeAmount), 0) "
                "FROM income "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND userID = '" + to_string(loggedInUserID) + "'";
            const char* q_total_income = total_income_query.c_str();
            qstate = mysql_query(conn, q_total_income);
            MYSQL_RES* res_income = mysql_store_result(conn);
            MYSQL_ROW row_income = mysql_fetch_row(res_income);
            double totalIncome = stod(row_income[0]);

            // Calculate the total amount
            double totalAmount = totalIncome - totalExpenses;

            cout <<"| " << std::setw(13) << std::left << budgetID << "| " << budgetName << "\t| " << std::setw(13) << std::left << totalAmount << " |" << endl;

            // Free the result sets
            mysql_free_result(res_income);
            mysql_free_result(res_expenses);
        }

        // Free the result set for the main query
        mysql_free_result(res);

        cout << "-------------------------------------------------\n";
    }
    else {
        cout << "Error fetching data from 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();
    BudgetMenu(); // Or any menu function you want to return to
}

void MonthBudget() {
    system("cls");
    int month;
    cout << "\nEnter the month (1-12): ";
    cin >> month;
    cout << endl << endl;

    string select_budget_query = "SELECT budgetID, budgetName "
        "FROM budget "
        "GROUP BY budgetID";

    const char* q_budget = select_budget_query.c_str();
    qstate = mysql_query(conn, q_budget);

    if (!qstate) {
        res = mysql_store_result(conn);

        cout << "-----------------------------------------------------\n";
        cout << std::setw(15) << std::left << "Budget ID" << std::setw(17) << std::left << "| Budget Name" << std::setw(19) << std::left << "| Amount for Month " << month<< "|" << endl;
        cout << "-----------------------------------------------------\n";

        while (row = mysql_fetch_row(res)) {
            int budgetID = stoi(row[0]);
            string budgetName = row[1];

            // Calculate total expenses for the specified month
            string total_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) "
                "FROM expenses "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND MONTH(ExpensesDate) = '" + to_string(month) + "'";
                "AND userID = '" + to_string(loggedInUserID) + "'";
            const char* q_total_expenses = total_expenses_query.c_str();
            qstate = mysql_query(conn, q_total_expenses);
            MYSQL_RES* res_expenses = mysql_store_result(conn);
            MYSQL_ROW row_expenses = mysql_fetch_row(res_expenses);
            double totalExpenses = stod(row_expenses[0]);

            // Calculate total income for the specified month
            string total_income_query = "SELECT IFNULL(SUM(incomeAmount), 0) "
                "FROM income "
                "WHERE budgetID = '" + to_string(budgetID) + "' "
                "AND MONTH(IncomeDate) = '" + to_string(month) + "'";
                "AND userID = '" + to_string(loggedInUserID) + "'";
            const char* q_total_income = total_income_query.c_str();
            qstate = mysql_query(conn, q_total_income);
            MYSQL_RES* res_income = mysql_store_result(conn);
            MYSQL_ROW row_income = mysql_fetch_row(res_income);
            double totalIncome = stod(row_income[0]);

            // Calculate the total amount for the specified month
            double totalAmount = totalIncome - totalExpenses;

            cout << std::setw(15) << std::left << budgetID << "| " << std::setw(15) << std::left << budgetName << "| " << std::setw(17) << std::left << totalAmount <<" |" << endl;

            // Free the result sets
            mysql_free_result(res_income);
            mysql_free_result(res_expenses);
        }

        // Free the result set for the main query
        mysql_free_result(res);

        cout << "-----------------------------------------------------\n";
    }
    else {
        cout << "Error fetching data from 'budget' table. Query Execution Problem!" << mysql_errno(conn) << endl;
    }

    _getch();
    BudgetMenu();
}

void ExpenseReport() {
    system("cls");
    //budget table
    viewbudgetOnly();

    // Get the budget ID from the user
    int budgetID;
    cout << "\nEnter Budget ID: ";
    cin >> budgetID;
    cout << endl << endl;

    cout << "Expense Report for Budget ID " << budgetID << " (Past 5 Months)\n";
    cout << "\n-------------------------------------\n";
    cout << std::setw(20) << std::left << "| Month" << std::setw(15) << std::left << "| Total Expenses" <<"|" << endl;
    cout << "-------------------------------------\n";

    // Get the current month and year
    std::time_t now = std::time(0);
    std::tm* currentDate = std::localtime(&now);
    int currentMonth = currentDate->tm_mon + 1; // Months are zero-based, so add 1
    int currentYear = currentDate->tm_year + 1900; // Years since 1900

    // Iterate over the past 5 months
    for (int i = 0; i < 5; ++i) {
        // Calculate the month and year for the current iteration
        int reportMonth = (currentMonth - i - 1 + 12) % 12 + 1; // Subtract 1 before modulo to handle the wrap-around
        int reportYear = currentYear;
        if (currentMonth - i <= 0) {
            reportYear--; // Decrement the year if the calculated month is in the previous year
        }

        // Calculate total expenses for the specified month
        string total_expenses_query = "SELECT IFNULL(SUM(expensesAmount), 0) "
            "FROM expenses "
            "WHERE budgetID = '" + to_string(budgetID) + "' "
            "AND MONTH(ExpensesDate) = '" + to_string(reportMonth) + "' "
            "AND YEAR(ExpensesDate) = '" + to_string(reportYear) + "' "
            "AND userID = '" + to_string(loggedInUserID) + "'";
        const char* q_total_expenses = total_expenses_query.c_str();
        qstate = mysql_query(conn, q_total_expenses);
        MYSQL_RES* res_expenses = mysql_store_result(conn);
        MYSQL_ROW row_expenses = mysql_fetch_row(res_expenses);
        double totalExpenses = stod(row_expenses[0]);

        // Display the results
        cout << "| " << std::setw(18) << std::left << MonthToString(reportMonth, reportYear) <<"| " << std::setw(14) << std::left << totalExpenses <<"|" << endl;

        // Free the result set for the current iteration
        mysql_free_result(res_expenses);
    }

    cout << "-------------------------------------\n";

    _getch();
    BudgetMenu();
}

// Helper function to convert month number to month name
string MonthToString(int month, int year) {
    tm time_in = { 0, 0, 0, 1, month - 1, year - 1900 }; // Month is 0-based, subtracting 1900 from the year
    time_t time_temp = mktime(&time_in);

    if (time_temp == -1) {
        cerr << "Error converting time\n";
        return "";
    }

    tm const* time_out = localtime(&time_temp);

    ostringstream oss;
    oss << put_time(time_out, "%B %Y");
    return oss.str();
}
