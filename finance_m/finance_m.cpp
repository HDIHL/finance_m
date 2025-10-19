#include <iostream> 
#include <vector>   
#include <string>   
#include <fstream>  


//задание 3

using namespace std;

class Expense {
private:
    string category;
    double amount;
    string date;

public:
    Expense(string c, double a, string d) {           //конструктор
        category = c;
        amount = a;
        date = d;
    }

    string get_category() const { return category; }   //категория
    double get_amount() const { return amount; }       //сумма
    string get_date() const { return date; }           //дата
};


class Wallet {
private:
    string name;
    double balance;
    int type;

    vector<Expense> expenses;                          //список трат 

public:
    Wallet(string n, int t) {                          //конструктор
        name = n;
        balance = 0.0;
        type = t;
    }

    string get_name() const { return name; }          //имя кошелька

    void add_funds(double amount) {                   //метод добавления средств в кошелёк
        if (amount <= 0) {
            cout << "amount must be positive" << endl;
            return;
        }
        balance += amount;
        cout << "wallet " << name << " credited with " << amount << endl;
    }

    void add_expense(string category, double amount, string date) {
        if (amount <= 0) {
            cout << "amount must be positive" << endl;
            return;
        }

        if (type == 0) {
            if (amount > balance) {                     //проверка баланса
                cout << "not enough funds" << endl;
                return;
            }
        }
        else {
            if (balance - amount < -1000) {             //кредитный лимит 
                cout << "credit limit exceeded (-1000)" << endl;
                return;
            }
        }

        balance -= amount;                              //списываем сумму
        expenses.push_back(Expense(category, amount, date));   //сохраняем информацию о тратах
        cout << "expense added: " << category << " " << amount << " on " << date << endl;
    }

    //возвращает все траты, которые произошли между датами
    vector<Expense> get_expenses_in_range(string start_date, string end_date) const {
        vector<Expense> filtered;                       //вектор для хранения отфильтрованных трат

        for (int i = 0; i < (int)expenses.size(); i++) {  //приведение типа, чтобы не было предупреждений компилятора о сравнении разных типов
            string d = expenses[i].get_date();
            if (d >= start_date && d <= end_date) {     //сравнение строки даты
                filtered.push_back(expenses[i]);
            }
        }
        return filtered;
    }

    void save_report(string start_date, string end_date) const {      //сохраняет отчет по тратам в файл
        vector<Expense> filtered = get_expenses_in_range(start_date, end_date);
        if (filtered.size() == 0) {
            cout << "no expenses for this period" << endl;
            return;
        }

        string filename = "report_" + name + ".txt";      //имя файла для отчёта

        ofstream fout(filename);                          //поток для записи в файл
        if (!fout.is_open()) {                            //проверка на открытие файла          
            cout << "error opening file for writing" << endl;
            return;
        }

        double total = 0;
        fout << "report from " << start_date << " to " << end_date << "\n"; //заголовок отчёта

        //запись каждой нужной траты в файл
        for (int i = 0; i < (int)filtered.size(); i++) {
            fout << filtered[i].get_date() << " | " << filtered[i].get_category() << " | " << filtered[i].get_amount() << "\n";
            total += filtered[i].get_amount(); //сумма расходов
        }

        fout << "total spent: " << total << "\n";            //итоговая сумма расходов
        fout << "current balance: " << balance << "\n";      //текущий баланс кошелька

        fout.close();

        cout << "report saved to " << filename << endl;      //сообщение о сохранении
    }

    //"бульбашкове сортування" по убыванию суммы трат
    void bubble_sort_expenses(vector<Expense>& arr) const {
        int n = (int)arr.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (arr[j].get_amount() < arr[j + 1].get_amount()) {
                    Expense temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    //сохранение топ 3 траты за период 
    void save_top_expenses(string start_date, string end_date) const {
        vector<Expense> filtered = get_expenses_in_range(start_date, end_date);
        if (filtered.size() == 0) {
            cout << "no expenses for this period" << endl;
            return;
        }

        bubble_sort_expenses(filtered);

        string filename = "top_expenses_" + name + ".txt";
        ofstream fout(filename.c_str());

        fout << "top 3 expenses from " << start_date << " to " << end_date << "\n";
        for (int i = 0; i < (int)filtered.size() && i < 3; i++) {                             //ограничение на 3 траты
            fout << i + 1 << ". " << filtered[i].get_category() << " | " << filtered[i].get_amount() << " | " << filtered[i].get_date() << "\n";
        }

        fout.close();
        cout << "top expenses saved to " << filename << endl;
    }

    void save_top_categories(string start_date, string end_date) const { //подсчет суммы по категория, с сортировкой и сохранением в файл
        vector<Expense> filtered = get_expenses_in_range(start_date, end_date);
        if (filtered.size() == 0) {
            cout << "no expenses for this period" << endl;
            return;
        }

        vector<string> categories;
        vector<double> sums;

        for (int i = 0; i < (int)filtered.size(); i++) {       //считаем сумму по каждой категории
            string cat = filtered[i].get_category();           //геттер для получения категории расхода
            double val = filtered[i].get_amount();             //геттер для получения суммы расхода

            int idx = -1;
            for (int j = 0; j < (int)categories.size(); j++) {
                if (categories[j] == cat) {
                    idx = j;
                    break;
                }
            }

            if (idx == -1) {
                categories.push_back(cat);
                sums.push_back(val);
            }
            else {
                sums[idx] += val;
            }
        }

        //(бульбашкове сортування)
        int n = (int)categories.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (sums[j] < sums[j + 1]) {
                    double tempSum = sums[j];
                    sums[j] = sums[j + 1];
                    sums[j + 1] = tempSum;

                    string tempCat = categories[j];
                    categories[j] = categories[j + 1];
                    categories[j + 1] = tempCat;
                }
            }
        }

        string filename = "top_categories_" + name + ".txt";
        ofstream fout(filename.c_str());

        fout << "top 3 categories from " << start_date << " to " << end_date << "\n";
        for (int i = 0; i < n && i < 3; i++) {
            fout << i + 1 << ". " << categories[i] << " | " << sums[i] << "\n";
        }

        fout.close();
        cout << "top categories saved to " << filename << endl;
    }
};

void choose_period(string& start_date, string& end_date) {    //функция для выбора периода вручную 
    int choice;
    cout << "choose period:\n";
    cout << "1. day\n";
    cout << "2. week\n";
    cout << "3. month\n";
    cout << "enter number: ";
    cin >> choice;

    string today;
    cout << "enter today's date (0000-00-00): ";
    cin >> today;

    if (choice == 1) {
        start_date = today;
        end_date = today;
    }
    else if (choice == 2) {
        cout << "enter week start date (0000-00-00): ";
        cin >> start_date;
        end_date = today;
    }
    else if (choice == 3) {
        cout << "enter month start date (0000-00-00): ";
        cin >> start_date;
        end_date = today;
    }
    else {
        cout << "invalid choice, using today as default\n";
        start_date = today;
        end_date = today;
    }
}

int main() {
    vector<Wallet> wallets;     //список кошельков
    int choice;

    while (true) {
        cout << "\nmenu:\n";
        cout << "1. create wallet\n";
        cout << "2. add funds\n";
        cout << "3. add expense\n";
        cout << "4. save report\n";
        cout << "5. save top 3 expenses\n";
        cout << "6. save top 3 categories\n";
        cout << "7. exit\n";
        cout << "enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name;
            int type;
            cout << "enter wallet name: ";
            cin >> name;
            cout << "wallet type (0 - debit, 1 - credit): ";
            cin >> type;
            wallets.push_back(Wallet(name, type));
            cout << "wallet created\n";
        }
        else if (choice == 2) {
            if (wallets.size() == 0) {
                cout << "no wallets created\n";
                continue;
            }
            string name;
            double amount;
            cout << "enter wallet name to add funds: ";
            cin >> name;
            cout << "enter amount to add: ";
            cin >> amount;

            bool found = false;
            for (int i = 0; i < (int)wallets.size(); i++) {
                if (wallets[i].get_name() == name) {
                    wallets[i].add_funds(amount);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "wallet not found\n";

        }
        else if (choice == 3) {
            if (wallets.size() == 0) {
                cout << "no wallets created\n";
                continue;
            }
            string name, category, date;
            double amount;
            cout << "enter wallet name: ";
            cin >> name;
            cout << "enter expense category: ";
            cin >> category;
            cout << "enter amount: ";
            cin >> amount;
            cout << "enter date (0000-00-00): ";
            cin >> date;

            bool found = false;
            for (int i = 0; i < (int)wallets.size(); i++) {
                if (wallets[i].get_name() == name) {
                    wallets[i].add_expense(category, amount, date);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "wallet not found\n";

        }
        else if (choice == 4) {
            if (wallets.size() == 0) {
                cout << "no wallets created\n";
                continue;
            }
            string name, start_date, end_date;
            cout << "enter wallet name to save report: ";
            cin >> name;
            choose_period(start_date, end_date);

            bool found = false;
            for (int i = 0; i < (int)wallets.size(); i++) {
                if (wallets[i].get_name() == name) {
                    wallets[i].save_report(start_date, end_date);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "wallet not found\n";

        }
        else if (choice == 5) {
            if (wallets.size() == 0) {
                cout << "no wallets created\n";
                continue;
            }
            string name, start_date, end_date;
            cout << "enter wallet name to save top 3 expenses: ";
            cin >> name;
            choose_period(start_date, end_date);

            bool found = false;
            for (int i = 0; i < (int)wallets.size(); i++) {
                if (wallets[i].get_name() == name) {
                    wallets[i].save_top_expenses(start_date, end_date);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "wallet not found\n";

        }
        else if (choice == 6) {
            if (wallets.size() == 0) {
                cout << "no wallets created\n";
                continue;
            }
            string name, start_date, end_date;
            cout << "enter wallet name to save top 3 categories: ";
            cin >> name;
            choose_period(start_date, end_date);

            bool found = false;
            for (int i = 0; i < (int)wallets.size(); i++) {
                if (wallets[i].get_name() == name) {
                    wallets[i].save_top_categories(start_date, end_date);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "wallet not found\n";

        }
        else if (choice == 7) {
            break;
        }
        else {
            cout << "error\n";
        }
    }

    return 0;
}

