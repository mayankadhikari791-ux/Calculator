#include "mainwindow.h"
#include "./ui_mainwindow.h"

double firstNum;
bool userIsTypingSecondNumber = false;

// Stores the number currently being typed
QString currentNumber = "";

// Stores what should be displayed on the calculator
QString expression = "";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(ui->pushButton_0,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_1,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_2,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_3,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_4,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_5,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_6,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_7,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_8,SIGNAL(released()),this,SLOT(digit_pressed()));
    connect(ui->pushButton_9,SIGNAL(released()),this,SLOT(digit_pressed()));

    connect(ui->pushButton_plusMinus,SIGNAL(released()),this,SLOT(unary_operation_pressed()));
    connect(ui->pushButton_percent,SIGNAL(released()),this,SLOT(unary_operation_pressed()));

    connect(ui->pushButton_add,SIGNAL(released()),this,SLOT(binary_operation_pressed()));
    connect(ui->pushButton_subtract,SIGNAL(released()),this,SLOT(binary_operation_pressed()));
    connect(ui->pushButton_multiply,SIGNAL(released()),this,SLOT(binary_operation_pressed()));
    connect(ui->pushButton_divide,SIGNAL(released()),this,SLOT(binary_operation_pressed()));

    ui->pushButton_add->setCheckable(true);
    ui->pushButton_subtract->setCheckable(true);
    ui->pushButton_multiply->setCheckable(true);
    ui->pushButton_divide->setCheckable(true);

    ui->label->setText("0");
}


MainWindow::~MainWindow()
{
    delete ui;
}


// ----------------------------------------------------
// NUMBER BUTTONS
// ----------------------------------------------------

void MainWindow::digit_pressed()
{
    QPushButton *button = (QPushButton*)sender();

    QString digit = button->text();

    // If this is the first digit after pressing an operator
    if (userIsTypingSecondNumber)
    {
        currentNumber = digit;
        userIsTypingSecondNumber = false;
    }
    else
    {
        // Don't add multiple zeros at the beginning
        if (currentNumber == "0")
        {
            if (digit != "0")
            {
                currentNumber = digit;
            }
        }
        else
        {
            currentNumber += digit;
        }
    }

    // Show expression + current number
    ui->label->setText(expression + currentNumber);
}


// ----------------------------------------------------
// DECIMAL BUTTON
// ----------------------------------------------------

void MainWindow::on_pushButton_decimal_released()
{
    if (currentNumber.contains("."))
    {
        return;
    }

    if (currentNumber == "")
    {
        currentNumber = "0.";
    }
    else
    {
        currentNumber += ".";
    }

    ui->label->setText(expression + currentNumber);
}


// ----------------------------------------------------
// +/- AND %
// ----------------------------------------------------

void MainWindow::unary_operation_pressed()
{
    QPushButton *button = (QPushButton*)sender();

    if (currentNumber == "")
    {
        return;
    }

    double number = currentNumber.toDouble();

    if (button->text() == "+/-")
    {
        number = number * -1;
    }

    if (button->text() == "%")
    {
        number = number * 0.01;
    }

    currentNumber = QString::number(number, 'g', 15);

    ui->label->setText(expression + currentNumber);
}


// ----------------------------------------------------
// CLEAR BUTTON
// ----------------------------------------------------

void MainWindow::on_pushButton_clear_released()
{
    // IMPORTANT:
    // Don't use setCheckable(false)
    // We only want to uncheck the buttons.

    ui->pushButton_add->setChecked(false);
    ui->pushButton_subtract->setChecked(false);
    ui->pushButton_multiply->setChecked(false);
    ui->pushButton_divide->setChecked(false);

    firstNum = 0;

    currentNumber = "";
    expression = "";

    userIsTypingSecondNumber = false;

    ui->label->setText("0");
}


// ----------------------------------------------------
// EQUALS BUTTON
// ----------------------------------------------------

void MainWindow::on_pushButton_equals_released()
{
    if (currentNumber == "")
    {
        return;
    }

    double secondNum = currentNumber.toDouble();
    double result = 0;

    if (ui->pushButton_add->isChecked())
    {
        result = firstNum + secondNum;

        ui->pushButton_add->setChecked(false);
    }
    else if (ui->pushButton_subtract->isChecked())
    {
        result = firstNum - secondNum;

        ui->pushButton_subtract->setChecked(false);
    }
    else if (ui->pushButton_multiply->isChecked())
    {
        result = firstNum * secondNum;

        ui->pushButton_multiply->setChecked(false);
    }
    else if (ui->pushButton_divide->isChecked())
    {
        if (secondNum == 0)
        {
            ui->label->setText("Error");

            currentNumber = "";
            expression = "";

            return;
        }

        result = firstNum / secondNum;

        ui->pushButton_divide->setChecked(false);
    }
    else
    {
        return;
    }

    // Display result
    currentNumber = QString::number(result, 'g', 15);

    expression = "";

    ui->label->setText(currentNumber);

    userIsTypingSecondNumber = false;
}


// ----------------------------------------------------
// +, -, *, / BUTTONS
// ----------------------------------------------------

void MainWindow::binary_operation_pressed()
{
    QPushButton *button = (QPushButton*)sender();

    // If there is no number, don't do anything
    if (currentNumber == "")
    {
        return;
    }

    // Store first number
    firstNum = currentNumber.toDouble();

    // Get operator
    QString operation = button->text();

    // Create expression shown on calculator
    expression = currentNumber + " " + operation + " ";

    // Clear current number so next digits become second number
    currentNumber = "";

    // Tell digit_pressed() that we are entering second number
    userIsTypingSecondNumber = true;

    // Uncheck all other operation buttons
    ui->pushButton_add->setChecked(false);
    ui->pushButton_subtract->setChecked(false);
    ui->pushButton_multiply->setChecked(false);
    ui->pushButton_divide->setChecked(false);

    // Check the button that was pressed
    button->setChecked(true);

    // Show expression
    ui->label->setText(expression);
}