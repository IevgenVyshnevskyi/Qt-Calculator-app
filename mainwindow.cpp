// Коротко про головне:
//  connect(...) — зв’язує кнопку з функцією, яка реагує на її натискання.
//  sender() — визначає, яка саме кнопка викликала сигнал.
//  setCheckable(true) / isChecked() — використовується для запам’ятовування вибраної операції.
//  QString::number() — перетворює число у текст для відображення.
//  ui->result_show — поле (скоріше за все QLabel (також може бути QLineEdit)), що показує результат.

// Підключаємо заголовковий файл класу MainWindow, у якому оголошено сам клас
#include "mainwindow.h"

// Підключаємо файл, який генерує Qt Designer (містить доступ до елементів UI)
#include "ui_mainwindow.h"

// Підключаємо класи для роботи з кнопками і діалоговими вікнами
#include <QPushButton>
#include <QMessageBox>

// Оголошуємо глобальну змінну для зберігання першого введеного числа
double num_first;

// Початок реалізації конструктора класу MainWindow
MainWindow::MainWindow(QWidget *parent)
    // Викликаємо конструктор базового класу QMainWindow і передаємо йому батьківський віджет
    : QMainWindow(parent)
    // Ініціалізуємо вказівник ui, створюючи новий об'єкт Ui::MainWindow
    , ui(new Ui::MainWindow)
{
    // Ініціалізуємо елементи інтерфейсу, які були створені в Qt Designer
    ui->setupUi(this);

    // Підключаємо сигнали кнопок цифр до одного слоту digits_numbers()
    // Викликаємо механізм підключення сигналів і слотів (QObject::connect)
    // sender (у нас: ui->pushButton_0) — об'єкт, який посилає сигнал: тут кнопка з інтерфейсу
    // ui->pushButton_0 — вказівник на конкретну кнопку (створену в .ui)
    // &QPushButton::clicked (який подія буде виконана (у нас "clicked"), щоб спрацював слот "digits_numbers") — адреса сигнатури сигналу (pointer-to-member signal)
    // receiver — об'єкт, що приймає сигнал: тут поточний екземпляр MainWindow
    // this — вказівник на поточний об'єкт (отримувач сигналу)
    // &MainWindow::digits_numbers — адреса слота (pointer-to-member slot), який буде викликаний
    // результат — QMetaObject::Connection (не показано), крапка з комою завершує вираз
    connect(ui->pushButton_0, &QPushButton::clicked, this, &MainWindow::digits_numbers);

    connect(ui->pushButton_1, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_4, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_5, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_6, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_7, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_8, &QPushButton::clicked, this, &MainWindow::digits_numbers);
    connect(ui->pushButton_9, &QPushButton::clicked, this, &MainWindow::digits_numbers);

    // Підключаємо кнопки ± і % до слоту operations(), який обробляє зміни знаку і відсотки
    connect(ui->pushButton_plus_minus, &QPushButton::clicked, this, &MainWindow::operations);
    connect(ui->pushButton_percent, &QPushButton::clicked, this, &MainWindow::operations);

    // Підключаємо арифметичні кнопки до слоту math_operations()
    connect(ui->pushButton_plus, &QPushButton::clicked, this, &MainWindow::math_operations);
    connect(ui->pushButton_minus, &QPushButton::clicked, this, &MainWindow::math_operations);
    connect(ui->pushButton_multiply, &QPushButton::clicked, this, &MainWindow::math_operations);
    connect(ui->pushButton_divide, &QPushButton::clicked, this, &MainWindow::math_operations);

    // Робимо кнопки арифметичних операцій перемикачами (toggle)
    // обимо кнопку "плюс" переключуваною (checkable) — вона тепер має стан "увімкнено/вимкнено"
    // setCheckable — метод класу QAbstractButton (від якого успадкований QPushButton).
    // Він задає, чи може кнопка зберігати стан "checked" (позначену позицію).
    // Якщо передати true, кнопка буде поводитись як перемикач (toggle): при кліку її внутрішній стан переходить між checked та unchecked.
    ui->pushButton_plus->setCheckable(true);
    // Навіщо це в твоєму коді (контекст)
    // У цьому проєкті ми робимо кнопки +, -, *, / перемикачами, щоб:
    // - запам’ятати, яка операція обрана (стан кнопки = вибрана операція),
    // - потім у on_pushButton_sum_clicked() перевірити ui->pushButton_plus->isChecked() і виконати відповідну операцію.
    // - Це зручний підхід: не потрібно додаткової змінної для збереження вибору операції.

    ui->pushButton_minus->setCheckable(true);
    ui->pushButton_multiply->setCheckable(true);
    ui->pushButton_divide->setCheckable(true);

    //Корисні методи, які працюють разом з setCheckable
    // - bool isChecked() const; — повертає поточний стан.
    // - void setChecked(bool checked); — програмно встановити стан (наприклад, setChecked(false) щоб зняти вибір).
    // - void setAutoExclusive(bool) / QButtonGroup::setExclusive(true) — дозволяють зробити набір перемикачів взаємовиключними (тільки одна кнопка в групі може бути checked одночасно).
    // - Примітка: setAutoExclusive(true) працює не для всіх випадків автоматично;
    //   більш надійний спосіб — створити QButtonGroup, додати туди кнопки і викликати group->setExclusive(true).
}

// Деструктор класу — звільняє пам’ять, яку займає інтерфейс користувача
MainWindow::~MainWindow()
{
    delete ui;
}

// Слот, який викликається при натисканні будь-якої цифрової кнопки
void MainWindow::digits_numbers(){

    // Отримуємо адресу об’єкта, який викликав сигнал (натиснуту кнопку)
    QPushButton *button = (QPushButton *)sender();

    // Оголошуємо змінні для обробки чисел
    double all_numbers;
    QString new_label;

    // Якщо у вікні результату вже є десяткова крапка і натиснута "0"
    if(ui->result_show->text().contains(".") && button->text() == "0"){
        // Просто додаємо "0" до рядка
        new_label  = ui->result_show->text() + button->text();
    } else {
        // Інакше перетворюємо текст на число і додаємо нову цифру
        all_numbers = (ui->result_show->text() + button->text()).toDouble();
        // Перетворюємо число назад у рядок з точністю до 15 знаків
        new_label = QString::number(all_numbers, 'g', 15);
    }

    // Виводимо новий рядок на екран (у віджет result_show)
    ui->result_show->setText(new_label);
};

// Слот для обробки натискання кнопки з десятковою крапкою
void MainWindow::on_pushButton_dot_clicked()
{
    // Якщо крапки ще немає — додаємо її до тексту
    if(!ui->result_show->text().contains(".")){
        ui->result_show->setText(ui->result_show->text() + ".");
    }
}

// Слот для обробки операцій ± та %
void MainWindow::operations()
{
    // Отримуємо кнопку, яка викликала подію
    // sender() - визначає, яка саме кнопка викликала сигнал
    QPushButton *button = (QPushButton *)sender();
    double all_numbers;
    QString new_label;

    // Якщо натиснута кнопка "+/-" — міняємо знак числа
    if(button->text() == "+/-"){
        all_numbers = (ui->result_show->text()).toDouble();
        all_numbers = all_numbers * -1;
        new_label = QString::number(all_numbers, 'g', 15);
        ui->result_show->setText(new_label);
    }

    // Якщо натиснута кнопка "%" — переводимо число у відсотки
    if(button->text() == "%"){
        all_numbers = (ui->result_show->text()).toDouble();
        all_numbers = all_numbers * 0.01;
        new_label = QString::number(all_numbers, 'g', 15);
        ui->result_show->setText(new_label);
    }
}

// Слот, який спрацьовує при натисканні однієї з арифметичних кнопок (+, -, ×, ÷)
void MainWindow::math_operations()
{
    // Визначаємо, яка кнопка була натиснута
    QPushButton *button = (QPushButton *)sender();

    // Зберігаємо перше введене число у глобальну змінну
    num_first = ui->result_show->text().toDouble();

    // Очищаємо екран перед введенням другого числа
    ui->result_show->setText("");

    // Активуємо стан натиснутої кнопки (щоб знати, яка операція обрана)
    button->setChecked(true);
}

// Слот, який викликається при натисканні кнопки "AC" (очистити все)
void MainWindow::on_pushButton_AC_clicked()
{
    // Знімаємо виділення з усіх кнопок операцій
    ui->pushButton_plus->setChecked(false);
    ui->pushButton_minus->setChecked(false);
    ui->pushButton_multiply->setChecked(false);
    ui->pushButton_divide->setChecked(false);

    // Скидаємо відображення результату до "0"
    ui->result_show->setText("0");
}

// Слот для кнопки "=", який обчислює результат
void MainWindow::on_pushButton_sum_clicked()
{
    double labelNumber, num_second;
    QString new_label;

    // Зчитуємо друге введене число
    num_second = ui->result_show->text().toDouble();

    // Якщо активна кнопка "+"
    if(ui->pushButton_plus->isChecked()){
        labelNumber = num_first + num_second;
        new_label = QString::number(labelNumber, 'g', 15);
        ui->result_show->setText(new_label);
        ui->pushButton_plus->setChecked(false);
    }

    // Якщо активна кнопка "-"
    if(ui->pushButton_minus->isChecked()){
        labelNumber = num_first - num_second;
        new_label = QString::number(labelNumber, 'g', 15);
        ui->result_show->setText(new_label);
        ui->pushButton_minus->setChecked(false);
    }

    // Якщо активна кнопка "×"
    if(ui->pushButton_multiply->isChecked()){
        labelNumber = num_first * num_second;
        new_label = QString::number(labelNumber, 'g', 15);
        ui->result_show->setText(new_label);
        ui->pushButton_multiply->setChecked(false);
    }

    // Якщо активна кнопка "÷"
    if(ui->pushButton_divide->isChecked()){
        // Перевіряємо, чи не ділимо на нуль
        if(num_second == 0){
            ui->result_show->setText("0");
        } else {
            labelNumber = num_first / num_second;
            new_label = QString::number(labelNumber, 'g', 15);
            ui->result_show->setText(new_label);
        }
        ui->pushButton_divide->setChecked(false);
    }
}
