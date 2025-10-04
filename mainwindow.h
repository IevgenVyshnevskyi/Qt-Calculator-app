// Коротко про головне:
//  #ifndef / #define / #endif — захист від подвійного включення.
//  Q_OBJECT — активує систему сигналів і слотів.
//  Ui::MainWindow *ui — вказівник на об’єкт, створений Qt Designer.
//  private slots: — методи, які реагують на події в UI.
//  MainWindow(QWidget *parent = nullptr) — конструктор, який ініціалізує головне вікно.

// Захисна директива — запобігає повторному включенню цього ж заголовочного файлу
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// Підключаємо базовий клас QMainWindow із бібліотеки QtWidgets
#include <QMainWindow>

// Початок Qt-простору імен для автоматично згенерованого класу інтерфейсу (Ui)
QT_BEGIN_NAMESPACE

// Оголошення простору імен Ui, у якому Qt Designer створює клас MainWindow (ui-файл)
namespace Ui {
class MainWindow;
}

QT_END_NAMESPACE // Завершує оголошення простору імен Ui

// Оголошення класу MainWindow, який успадковується від QMainWindow
class MainWindow : public QMainWindow
{
    // Макрос Qt, який вмикає механізм сигналів і слотів (meta-object system)
    Q_OBJECT

public:
    // Конструктор класу. QWidget *parent = nullptr означає,
    // що за замовчуванням цей об’єкт не має батьківського віджета
    MainWindow(QWidget *parent = nullptr);

    // Деструктор — викликається при знищенні об’єкта MainWindow
    ~MainWindow();

private:
    // Вказівник на об’єкт класу Ui::MainWindow, який згенеровано Qt Designer
    // Він відповідає за графічний інтерфейс (елементи форми, кнопки тощо)
    Ui::MainWindow *ui;

private slots:
    // Слоти — спеціальні функції, які реагують на сигнали (наприклад, натискання кнопки)
    // Ці методи будуть викликані при певних діях користувача

    // Обробляє натискання цифрових кнопок (0–9)
    void digits_numbers();

    // Обробляє натискання кнопки з крапкою (десяткова точка)
    void on_pushButton_dot_clicked();

    // Обробляє базові арифметичні операції (додавання, віднімання тощо)
    void operations();

    // Обробляє натискання кнопки "AC" (скидання)
    void on_pushButton_AC_clicked();

    // Обробляє натискання кнопки "sum" (= або результат)
    void on_pushButton_sum_clicked();

    // Додатковий слот для виконання математичних операцій (наприклад, множення, ділення)
    void math_operations();
};

// Завершення захисної директиви — показує, де закінчується файл
#endif // MAINWINDOW_H
