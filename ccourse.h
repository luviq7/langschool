#ifndef CCOURSE_H
#define CCOURSE_H

#include <QString>
#include <QDebug>
#include <QUuid>

// Клас описує один мовний курс
class CCourse {
private:
    QString m_sUUID;     // Унікальний ID
    QString m_sAddress;  // Адреса для офлайн курсів
    QString m_sLanguage; // Мова
    QString m_sLevel;    // Рівень
    QString m_sTeacher;  // Викладач
    double  m_dPrice;    // Ціна
    bool    m_bIsOnline; // Чи це онлайн курс

public:
    // Конструктори
    CCourse();

    // Конструктор з параметрами
    // sUUID в кінці для завантаження з файлу
    CCourse(const QString& sLang, const QString& sLvl, const QString& sTeach, double dPr, bool bOnline, const QString& sAddr = "", const QString& sUUID = "");
    // Оператори зчитування/виведення об'єкту курсу
    friend QTextStream& operator<<(QTextStream& out, const CCourse& c);
    friend QTextStream& operator>>(QTextStream& in, CCourse& c);
    // Оператор порівняння
    bool operator==(const CCourse& other) const;

    // Геттери
    QString getUUID() const;
    QString getAddress() const;
    QString getLanguage() const;
    QString getLevel() const;
    QString getTeacher() const;
    double  getPrice() const;
    bool    isOnline() const;

    // Сеттери
    void setAddress(const QString& sAddress);
    void setLanguage(const QString& sLanguage);
    void setLevel(const QString& sLevel);
    void setTeacher(const QString& sTeacher);
    void setPrice(double dPrice);
    void setOnline(bool bIsOnline);

    // Вивід в консоль
    void print() const;
};

#endif // CCOURSE_H
