# 💰 Children Financial Tracker

A console-based financial management system built with **C++** and **MySQL**, designed to help parents monitor and manage their children's spending habits and budgets.

---

## 📌 About The Project

The Children Financial Tracker bridges the gap between traditional parenting and the needs of a cashless society. It provides parents with real-time visibility into their children's finances, while teaching children responsible money management from an early age.

This project was developed as part of **Workshop 1** at **Universiti Teknikal Malaysia Melaka (UTeM)**, Faculty of Information and Communication Technology (FTMK).

---

## 👥 User Roles

### 👨‍👩‍👧 Parent
- Register and manage children accounts
- Set and update budget limits
- Allocate money to children's budgets
- Approve or reject children's money requests
- View monthly budget reports and spending trends

### 👦 Child
- Log daily expense transactions
- Submit requests for additional budget
- View current budget balances
- Track personal spending history

---

## 🧩 Modules

| Module | Description |
|---|---|
| Authentication | Separate login for Parent and Child |
| Children Account Management | Register, view, and delete child accounts |
| Budget Management | Add budgets and update spending limits |
| Children Budgeting | Allocate funds to specific children |
| Budget Request | Children request extra funds; parents approve/reject |
| Transaction | Children record their daily expenses |
| Financial Report | Monthly summaries and 5-month spending trends |

---

## 🗄️ Database Schema

The system uses **MySQL** with the following tables:
- `user` — stores child accounts (userID, username, password)
- `budget` — budget categories (budgetID, budgetName)
- `budgetlimits` — spending limits per child per budget
- `allocation` — funds allocated to each child
- `expenses` — expense transactions made by children
- `request` — money requests submitted by children

---

## ⚙️ Tech Stack

- **Language:** C++
- **Database:** MySQL
- **Platform:** Windows
- **IDE:** Microsoft Visual Studio

---

## 🚀 Getting Started

### Prerequisites
- Windows OS
- Microsoft Visual Studio
- MySQL Server installed and running

### Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/your-username/children-financial-tracker.git
   cd children-financial-tracker
   ```

2. **Set up the database**
   - Open MySQL and create a new database
   - Import the provided `.sql` file to set up the tables
   ```sql
   SOURCE database/children_financial_tracker.sql;
   ```

3. **Configure database connection**
   - Open the project in Visual Studio
   - Update the database credentials in the source code (host, username, password, database name)

4. **Build and run**
   - Open the `.sln` file in Visual Studio
   - Build the project and run

---

## 📸 Screenshots

> *(Add screenshots of your application here)*

---

## 🔮 Future Improvements

- 📱 Mobile app version for easier access on the go
- 🏆 Rewards system to motivate children to meet their financial goals
- 💬 User feedback feature for continuous improvement

---

## 👨‍💻 Author

**Syahmi Faiz Bin Arman**  
Matric No: B032210429  
Program: BITS  
Universiti Teknikal Malaysia Melaka (UTeM)

---

## 📄 Supervisor

**Ts. Maslita Binti Abd Aziz**  
Faculty of Information and Communication Technology, UTeM
