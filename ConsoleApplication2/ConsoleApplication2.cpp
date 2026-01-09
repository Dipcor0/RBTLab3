#include <iostream> // Подключение ввод/вывод
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <windows.h>
using namespace std;

char logo_tasks[] = "=== ЛАБОРАТОРНАЯ РАБОТА 3 ===\nЗадача 1. Анализатор успеваемости группы\nЗадача 2. Умный калькулятор с историей операций\nЗадача 3. Детектор палиндромов и анаграмм\nЗадача 4. Транспонирование матрицы произвольного размера\nЗадача 5. Система управления библиотекой книг\n0. Выход\n\nВыберите задачу: ";
char mes_after_task[] = "Задача завершена.\n1. Выполнить задачу еще раз\n2. Вернуться в главное меню\nВыберите действие: ";
int action;

char mes_error_int[] = "Неверный ввод. Пожалуйста, введите целое число: ";
char mes_error_float[] = "Неверный ввод. Пожалуйста, введите число: ";
float memory[5] = { 0, 0, 0, 0, 0 };

void clean_cin() {
    // Очистка флагов ошибок потока
    cin.clear();
    // суть этого блока в том, что идет проверка есть ли символы в буфере, и если
    // они есть, их удаляют
    if (cin.rdbuf()->in_avail() > 0) {
        cin.ignore(10000, '\n');
    }
}
void secure_cin_int(int* uk, char* mes) {
    clean_cin();
    while (!(std::cin >> *uk)) {
        cout << mes;
        clean_cin();
    }
    clean_cin();
}
void secure_cin_float(float* uk, char* mes) {
    clean_cin();
    while (!(std::cin >> *uk)) {
        cout << mes;
        clean_cin();
    }
    clean_cin();
}
bool repeat_task() {
    while (true) {
        cout << mes_after_task;
        secure_cin_int(&action, mes_error_int);
        cout << endl;
        if (action == 1) {
            return true;
        }
        else if (action == 2) {
            return false;
        }
        else {
            cout << "Введите определенное действие!\n";
        }
    }
}


void cout_list_values(char* names, int* values, int n) {
    int index = 0;
    int cur_p = 0;
    while (names[index] != '\0') {
        if (names[index] == '\n') {
            float summa = 0;
            cout << " - [ ";
            for (int i = 0; i < n; i++) {
                cout << values[cur_p * n + i] << ' ';
                summa += values[cur_p * n + i];
            }
            cout << "]";
            cur_p++;

            cout << " => " << summa / n << endl;
        }
        else {
            cout << names[index];
        }
        index++;
    }
}
void mod(int n2, int n3, int n4, int n5){
    int numbers[] = { n2, n3, n4, n5 };
    cout << "Мод: ";
    for (int i = 0; i < 4; i++) {
        if (numbers[i] >= n2 &&
            numbers[i] >= n3 &&
            numbers[i] >= n4 &&
            numbers[i] >= n5) {
            cout << i + 2 << ' ';
        }
    }
    cout << "\n\n";
}
void task1() {
    char list[] = "1. Иван\n2. Тимофей\n3. Катя\n4. Кристина\n5. Маргорита\n6. Настя\n7. Каролина\n8. Юля\n9. Ульяна\n10. Миша\n11. Дима\n12. Влад\n13. Данна\n14. Арина\n15. Максим\n";
    int n = 4;
    int* numbers = new int[n * 15];

    float mid_value = 0;
    int bad_value = 0;
    float well_value = 0;
    int mod_value = 0;

    int q_2 = 0;
    int q_3 = 0;
    int q_4 = 0;
    int q_5 = 0;

    for (int i = 0; i < 15; i++) {
        float cur_value = 0;
        for (int j = 0; j < n; j++) {
            int n_new = rand() % 100 % 6;
            if (n_new <= 1) {
                n_new++;
                n_new++;
            }
            numbers[i * n + j] = n_new;
            mid_value += n_new;
            cur_value += n_new;

            if (n_new == 2) {
                q_2++;
            }
            else if (n_new == 3) {
                q_3++;
            }
            else if (n_new == 4) {
                q_4++;
            }
            else if (n_new == 5) {
                q_5++;
            }
        }

        if (cur_value / n < 3.0) {
            bad_value++;
        }
        else if (cur_value / n == 5.0) {
            well_value++;
        }
    }
    mid_value = mid_value / (n * 15);

    cout_list_values(list, numbers, n);
    cout << "Средний балл: " << mid_value << endl;
    cout << "Кол-во неуспевающих: " << bad_value << endl;
    cout << "Процент отличников: " << (well_value * 100) / 15 << endl;
    mod(q_2, q_3, q_4, q_5);
}



void update_memory(float* uk_mem, float new_res) {
    for (int i = 0; i < 4; i++) {
        uk_mem[i] = uk_mem[i + 1];
    }
    uk_mem[4] = new_res;
}
void cin_memory(float* uk_mem) {
    cout << "История: ";
    for (int i = 0; i <= 4; i++) {
        cout << uk_mem[i] << ' ';
    }
    cout << endl;
}
void task2() {
    char plus = '+';
    char minus = '-';
    char multip = '*';
    char div = '/';
    char mn[4] = "min";
    char mx[4] = "max";

    char* uk_plus = &plus;
    char* uk_minus = &minus;
    char* uk_multip = &multip;
    char* uk_div = &div;

    float num1, num2;
    char oper[4];

    cout << "Введите первое число: ";
    secure_cin_float(&num1, mes_error_float);

    cout << "Введите оператор (+, -, *, /, max, min): ";
    cin.getline(oper, 4);

    cout << "Введите второе число: ";
   secure_cin_float(&num2, mes_error_float);


    if (oper[0] == *uk_plus && strlen(oper) == 1) {
        cout << "Результат: " << num1 + num2 << endl;
        update_memory(memory, num1 + num2);
    }
    else if (oper[0] == *uk_minus && strlen(oper) == 1) {
        cout << "Результат: " << num1 - num2 << endl;
        update_memory(memory, num1 - num2);
    }
    else if (oper[0] == *uk_multip && strlen(oper) == 1) {
        cout << "Результат: " << num1 * num2 << endl;
        update_memory(memory, num1 * num2);
    }
    else if (oper[0] == *uk_div && strlen(oper) == 1) {
        if (num2 != 0) {
            cout << "Результат: " << num1 / num2 << endl;
            update_memory(memory, num1 / num2);
        }
        else {
            cout << "Делить на 0 нельзя!\n";
        }
    }
    else if (oper[0] == mx[0] && oper[1] == mx[1] && oper[2] == mx[2]) {
        if (num1 >= num2) {
            cout << "Результат: " << num1 << endl;
            update_memory(memory, num1);
        }
        else {
            cout << "Результат: " << num2 << endl;
            update_memory(memory, num2);
        }
    }
    else if (oper[0] == mn[0] && oper[1] == mn[1] && oper[2] == mn[2]) {
        if (num1 >= num2) {
            cout << "Результат: " << num2 << endl;
            update_memory(memory, num2);
        }
        else {
            cout << "Результат: " << num1 << endl;
            update_memory(memory, num1);
        }
    }
    else {
        cout << "Такого оператора не существует!\n";
    }
    cin_memory(memory);
    cout << endl;
}



void cin_line(char* line) {
    cin.clear();
    if (cin.rdbuf()->in_avail() > 0) {
        cin.ignore(10000, '\n');
    }

    cout << "Введите строку до 20 символов: ";
    cin.getline(line, 21);
}
void clean_line(char* uk_old, char* uk_new) {
    int index = 0;
    while (true) {
        if (uk_old[index] != ' ') {
            break;
        }
        index++;
    }

    int cur_new = 0;
    for (int i = index; i < strlen(uk_old); i++) {
        if (uk_old[i] != ' ') {
            uk_new[cur_new] = uk_old[i];
            cur_new++;
        }
        else if (uk_old[i - 1] != ' ') {
            uk_new[cur_new] = uk_old[i];
            cur_new++;
        }
    }
    if (uk_new[cur_new - 1] == ' ') {
        uk_new[cur_new - 1] = '\0';
    }
    else {
        uk_new[cur_new] = '\0';
    }
}

void lower_line(char* uk_old, char* uk_new) {
    for (int j = 0; j <= strlen(uk_old); j++) {
        if (isalpha(uk_old[j])) {
            uk_new[j] = tolower(uk_old[j]);
        }
        else {
            uk_new[j] = uk_old[j];
        }
    }
}
void delete_all_space(char* uk_old, char* uk_new) {
    int cur_new = 0;
    for (int i = 0; i < strlen(uk_old); i++) {
        if (uk_old[i] != ' ') {
            uk_new[cur_new] = uk_old[i];
            cur_new++;
        }
    }
    uk_new[cur_new] = '\0';
}

void reverse_line(char* uk_old, char* uk_new) {
    for (int i = 0; i <= strlen(uk_old); i++) {
        uk_new[i] = uk_old[strlen(uk_old) - 1 - i];
    }
    uk_new[strlen(uk_old)] = '\0';
}
int get_amount_words(char* line) {
    int counter = 0;
    char line_clear[21];
    clean_line(line, line_clear);

    for (int i = 0; i < strlen(line_clear); i++) {
        if (line_clear[i] == ' ') {
            counter += 1;
        }
    }

    if (strlen(line_clear) != 0) {
        return counter + 1;
    }
    return 0;
}

void get_max_word(char* line, char* save_word) {
    int max_len = 0;
    int index_max_word = 0;

    int counter = 0;

    for (int i = 0; i <= strlen(line); i++) {
        if (line[i] == ' ' || line[i] == '\0') {
            if (counter > max_len) {
                index_max_word = i - counter;
                max_len = counter;
            }
            counter = 0;
        }
        else {
            counter++;
        }
    }
    for (int i = 0; i < max_len; i++) {
        save_word[i] = line[index_max_word + i];
    }
    save_word[max_len] = '\0';
}
bool line_comparison(char* line1, char* line2) {
    if (strlen(line1) == strlen(line2)) {
        for (int i = 0; i < strlen(line1); i++) {
            if (line1[i] != line2[i]) {
                return false;
            }
        }
        return true;
    }
    return false;
}

void _sort_line(char* line) {
    int n = strlen(line);
    char z;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (line[j] > line[j + 1]) {
                z = line[j];
                line[j] = line[j + 1];
                line[j + 1] = z;
            }
        }
    }
}
bool check_anagram(char* line1, char* line2) {
    if (strlen(line1) == strlen(line2)) {
        char sort1[21];
        char sort2[21];

        strcpy_s(sort1, line1);
        strcpy_s(sort2, line2);

        _sort_line(sort1);
        _sort_line(sort2);

        for (int i = 0; i < strlen(sort1); i++) {
            if (sort1[i] != sort2[i]) {
                return false;
            }
        }
        return true;
    }
    return false;
}
void task3() {
    char orig_line1[21];

    char clear_line1[21];
    char lower_line1[21];
    char no_space_line1[21];
    char rev_line1[21];

    int amount_word1 = 0;
    char max_word1[21];

    bool pal1;


    char orig_line2[21];

    char clear_line2[21];
    char lower_line2[21];
    char no_space_line2[21];
    char rev_line2[21];

    int amount_word2 = 0;
    char max_word2[21];

    bool pal2;


    cin_line(orig_line1);
    cin_line(orig_line2);


    clean_line(orig_line1, clear_line1);
    clean_line(orig_line2, clear_line2);


    lower_line(clear_line1, lower_line1);
    lower_line(clear_line2, lower_line2);


    delete_all_space(lower_line1, no_space_line1);
    delete_all_space(lower_line2, no_space_line2);

    reverse_line(no_space_line1, rev_line1);
    reverse_line(no_space_line2, rev_line2);

    amount_word1 = get_amount_words(orig_line1);
    amount_word2 = get_amount_words(orig_line2);

    get_max_word(orig_line1, max_word1);
    get_max_word(orig_line2, max_word2);

    pal1 = line_comparison(no_space_line1, rev_line1);
    pal2 = line_comparison(no_space_line2, rev_line2);



    // первая строка
    cout << "\n=================================================================\n";
    cout << "Оригинальная первая строка: '" << orig_line1 << "'" << endl;
    cout << "Очищеная строка: '" << clear_line1 << "'" << endl;
    if (pal1) {
        cout << "Палидром? - " << "Да" << endl;
    }
    else {
        cout << "Палидром? - " << "Нет" << endl;
    }
    cout << "Кол-во слов в строке: " << amount_word1 << endl;
    cout << "Самое длинное слово в строке: '" << max_word1 << "'" << endl;


    // вторая строка
    cout << "=================================================================\n";
    cout << "Оригинальная вторая строка: '" << orig_line2 << "'" << endl;
    cout << "Очищеная строка: '" << clear_line2 << "'" << endl;
    if (pal2) {
        cout << "Палидром? - " << "Да" << endl;
    }
    else {
        cout << "Палидром? - " << "Нет" << endl;
    }
    cout << "Кол-во слов в строке: " << amount_word2 << endl;
    cout << "Самое длинное слово в строке: '" << max_word2 << "'" << endl;

    // анаграммы или нет
    cout << "=================================================================\n";
    if (check_anagram(no_space_line1, no_space_line2)) {
        cout << "Строки являются анаграммами(без учета пробелов и регистра)\n";
    }
    else {
        cout << "Строки НЕ являются анаграммами(без учета пробелов и регистра)\n";
    }
    cout << "=================================================================\n\n";
}



int** create_rand_matrix(int m, int n) {
    int** matrix = new int* [m];
    for (int i = 0; i < m; i++) {
        matrix[i] = new int[n];
        for (int j = 0; j < n; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
    return matrix;
}
int** creare_transpose_matrix(int** matrix, int m, int n) {
    int** tr_mat = new int* [n];
    for (int i = 0; i < n; i++) {
        tr_mat[i] = new int[m];
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            tr_mat[j][i] = matrix[i][j];
        }
    }
    return tr_mat;
}
void cout_matrix(int** matrix, int m, int n) {
    int* sum_col = new int[n];
    for (int i = 0; i < n; i++) {
        sum_col[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int sum_row = 0;
        for (int j = 0; j < n; j++) {
            sum_row += matrix[i][j];
            sum_col[j] += matrix[i][j];
            cout << matrix[i][j] << "\t";
        }
        cout << "|\t" << sum_row << endl;
    }

    for (int i = 0; i < n; i++) {
        cout << "-\t";
    }
    cout << endl;
    for (int i = 0; i < n; i++) {
        cout << sum_col[i] << "\t";
    }
    cout << endl << endl;
}
void clear_memory_matrix(int** matrix, int m) {
    for (int i = 0; i < m; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}
void task4() {
    int m, n;

    cout << "Введите кол-во строк(m): ";
    secure_cin_int(&m, mes_error_int);
    while (m <= 0) {
        cout << "Введите ПОЛОЖИТЕЛЬНОЕ кол-во строк(m): ";
        secure_cin_int(&m, mes_error_int);
    }

    cout << "Введите кол-во столбцов(n): ";
    secure_cin_int(&n, mes_error_int);
    while (n <= 0) {
        cout << "Введите ПОЛОЖИТЕЛЬНОЕ кол-во столбцов(n): ";
        secure_cin_int(&n, mes_error_int);
    }

    int** matrix = create_rand_matrix(m, n);
    int** trans_matrix = creare_transpose_matrix(matrix, m, n);

    cout << "\nИсходная матрица:\n";
    cout_matrix(matrix, m, n);

    cout << "Tранспонированная матрица:\n";
    cout_matrix(trans_matrix, n, m);

    clear_memory_matrix(matrix, m);
    clear_memory_matrix(trans_matrix, n);
}


struct Book
{
    string author;
    string name;
    int year;
};
Book* add_book(Book* data, int q) {
    cout << "\nДобавление книги!\n";
    string name, author;
    int year;

    cout << "Введите имя автора: ";
    getline(cin, author);
    cout << "Введите название книги: ";
    getline(cin, name);
    cout << "Введите год: ";
    secure_cin_int(&year, mes_error_int);

    Book* new_data = new Book[q + 1];
    for (int i = 0; i < q; i++) {
        new_data[i] = { data[i].author, data[i].name, data[i].year };
    }
    new_data[q] = { author , name, year };
    delete[] data;
    cout << "Книга добавлена!\n";
    return new_data;
}
Book* delete_book(Book* data, int* k) {
    cout << "\nУдаление книги!\n";
    if (*k <= 0) {
        cout << "Список пуст!\n";
        return data;
    }

    int q = *k;
    string name, author;
    int year;
    bool flag = false;

    cout << "Введите имя автора: ";
    getline(cin, author);
    cout << "Введите название книги: ";
    getline(cin, name);
    cout << "Введите год: ";
    secure_cin_int(&year, mes_error_int);

    for (int i = 0; i < q; i++) {
        if (data[i].author == author && data[i].name == name && data[i].year == year) {
            flag = true;
            break;
        }
    }

    if (flag) {
        Book* new_data = new Book[q - 1];
        int z = 0;

        for (int i = 0; i < q; i++) {
            if (data[i].author == author && data[i].name == name && data[i].year == year) {
                z++;
            }
            else {
                new_data[i - z] = { data[i].author, data[i].name, data[i].year };
            }
        }

        delete[] data;
        cout << "Книга удалена!\n";
        *k = (*k - 1);
        return new_data;
    }
    else {
        cout << "Книга не найдена!\n";
        return data;
    }
}
void search_name(Book* data, int q) {
    cout << "\nПоиск по имени!\n";
    if (q <= 0) {
        cout << "Список пуст!\n";
    }
    else {
        string name;

        cout << "Введите название книги: ";
        getline(cin, name);

        int counter = 1;
        for (int i = 0; i < q; i++) {
            if (data[i].name.find(name) != string::npos) {
                cout << counter << ". " << data[i].author << " - " << data[i].name << " - " << data[i].year << endl;
                counter++;
            }
        }
    }
}
void search_author(Book* data, int q) {
    cout << "\nПоиск по автору!\n";
    if (q <= 0) {
        cout << "Список пуст!\n";
    }
    else {
        string author;

        cout << "Введите имя автора: ";
        getline(cin, author);

        int counter = 1;
        for (int i = 0; i < q; i++) {
            if (data[i].author.find(author) != string::npos) {
                cout << counter << ". " << data[i].author << " - " << data[i].name << " - " << data[i].year << endl;
                counter++;
            }
        }
    }

}
void cout_books(Book* data, int q) {
    cout << "\nВывод книг:\n";
    if (q <= 0) {
        cout << "Список пуст!\n";
    }
    else {
        for (int i = 0; i < q; i++) {
            cout << i + 1 << ". " << data[i].author << " - " << data[i].name << " - " << data[i].year << endl;
        }
    }
}
void cout_books_sort_year(Book* data, int q) {
    if (q <= 0) {
        cout << "Список пуст!\n";
    }
    else {
        int** sort_inf = new int* [q];
        for (int i = 0; i < q; i++) {
            sort_inf[i] = new int[2];
            sort_inf[i][0] = i;
            sort_inf[i][1] = data[i].year;
        }

        for (int i = 0; i < q - 1; i++) {
            for (int j = 0; j < q - i - 1; j++) {
                if (sort_inf[j][1] > sort_inf[j + 1][1]) {
                    int i = sort_inf[j][0];
                    int z = sort_inf[j][1];
                    sort_inf[j][0] = sort_inf[j + 1][0];
                    sort_inf[j][1] = sort_inf[j + 1][1];
                    sort_inf[j + 1][0] = i;
                    sort_inf[j + 1][1] = z;
                }
            }
        }

        cout << "\nВывод книг:\n";
        for (int i = 0; i < q; i++) {
            cout << i + 1 << ". " << data[sort_inf[i][0]].author << " - " << data[sort_inf[i][0]].name << " - " << data[sort_inf[i][0]].year << endl;
        }

        for (int i = 0; i < q; i++) {
            delete[] sort_inf[i];
        }
        delete[] sort_inf;
    }
}
void task5() {
    char info[] = "==============\n1. Добавить книгу\n2. Удалить книгу\n3. Поиск по названию\n4. Поиск по автору\n5. Вывод всех книг\n6. Вывод всех книг сортированные по году\n7. Выход\n==============\n";

    Book* data = new Book[6];
    int quantity = 6;
    int command = 0;

    data[0] = { "Стивен Кинг", "Оно", 1986 };
    data[1] = { "Стивен Кинг", "Кладбище домашних животных", 1983 };
    data[2] = { "Лев Николаевич Толстой", "Война и мир. 1 том", 1865 };
    data[3] = { "Лев Николаевич Толстой", "Анна Каренина", 1875 };
    data[4] = { "Иван Сергеевич Тургенев", "Отцы и дети", 1862 };
    data[5] = { "Иван Сергеевич Тургенев", "Муму", 1854 };

    while (true) {
        cout << info << endl;
        cout << "Введите команду: ";
        secure_cin_int(&command, mes_error_int);

        if (command == 1) {
            data = add_book(data, quantity);
            quantity++;
        }
        else if (command == 2) {
            data = delete_book(data, &quantity);
        }
        else if (command == 3) {
            search_name(data, quantity);
        }
        else if (command == 4) {
            search_author(data, quantity);
        }
        else if (command == 5) {
            cout_books(data, quantity);
        }
        else if (command == 6) {
            cout_books_sort_year(data, quantity);
        }
        else if (command == 7) {
            break;
        }
        cout << endl;
    }

    delete[] data;
}



int main()
{
    setlocale(LC_ALL, "");
    int num_task = -1;
    srand(time(0));

    while (true) {
        if (num_task == -1 || num_task > 5 || num_task <= 0 || !repeat_task()) {
            cout << logo_tasks;
            secure_cin_int(&num_task, mes_error_int);
            cout << endl;
        }


        if (num_task == 1) {
            cout << "1. Анализатор успеваемости группы(Тип: статический массив)" << endl;
            task1();
        }
        else if (num_task == 2) {
            cout << "2. Умный калькулятор с историей операций(Тип: Указатели)" << endl;
            task2();
        }
        else if (num_task == 3) {
            cout << "3. Детектор палиндромов и анаграмм(Тип: Строки C-style)" << endl;
            task3();
        }
        else if (num_task == 4) {
            cout << "4. Транспонирование матрицы произвольного размера(Тип: Динамический массив)" << endl;
            task4();
        }
        else if (num_task == 5) {
            cout << "5. Система управления библиотекой книг(Тип: Динамические строки)" << endl;
            task5();
        }
        else if (num_task == 0) {
            break;
        }
        else {
            cout << "Такой задачи нет!\n";
        }
    }

    //delete[] logo_tasks;
    //delete[] mes_after_task;
    //delete[] mes_error_int;
    //delete[] memory;
    return 0;
}