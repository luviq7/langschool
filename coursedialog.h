#ifndef COURSEDIALOG_H
#define COURSEDIALOG_H

#include <QDialog>
#include <QSet>
#include <QPushButton>
#include <QMessageBox>
#include "ccourse.h"

namespace Ui {
class CourseDialog;
}

class CourseDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CourseDialog(QWidget *parent = nullptr);
    ~CourseDialog();

    // Очищення всіх полів форми (скидання до початкового стану)
    void clearFields();

    // Заповнення полів даними переданого курсу (режим редагування)
    void setCourseData(const CCourse& course);

    // Зчитування даних з полів форми та створення об'єкта курсу
    CCourse getCourseData() const;

    // Оновлення випадаючого списку адрес
    void setAddressList(const QSet<QString>& addresses);

    // Перевірка статусу: чи була натиснута кнопка видалення
    bool isDeleteRequested() const;

    // Перевизначений метод для обробки натискання "ОК"
    void accept() override;

private slots:
    // Слот зміни стану перемикача "Онлайн курс"
    void on_checkBox_isOnline_toggled(bool checked);

    // Слот обробки натискання кнопки "Видалити"
    void onDeleteButtonPressed();

private:
    Ui::CourseDialog *ui;
    QString m_sOriginalUUID; // Зберігає ID курсу при редагуванні
    bool m_bDeleteRequested; // Прапорець запиту на видалення
};

#endif // COURSEDIALOG_H
