#ifndef CLANGUAGESCHOOL_H
#define CLANGUAGESCHOOL_H

#include <QString>
#include <QVector>
#include <QFile>
#include <QTextStream>
#include <QMap>
#include <QSet>

#include "ccourse.h"

class CLanguageSchool {
private:
    // Вектор для зберігання всіх курсів
    QVector<CCourse> m_vCourses;

    // Сет для зберігання унікальних адрес (щоб не було дублікатів у списку)
    QSet<QString> m_vAddresses;

    // Мапа клієнтів: Ключ = Ім'я, Значення = Сет ID курсів
    QMap<QString, QSet<QString>> m_mClientRegistrations;

public:
    // Конструктори
    CLanguageSchool();
    CLanguageSchool(const QSet<QString>& vAddrs);

    // Конструктор копій (для створення копії школи)
    CLanguageSchool(const CLanguageSchool& other);

    // Перевантаження операторів для запису та читання з файлу
    friend QTextStream& operator<<(QTextStream& out, const CLanguageSchool& school);
    friend QTextStream& operator>>(QTextStream& in, CLanguageSchool& school);

    // Робота з курсами
    void addCourse(const CCourse& course);
    void updateCourse(const QString& sUUID, const CCourse& newCourseData);
    void deleteCourse(const QString& sUUID);

    CCourse* findCourseByUUID(const QString& sUUID);
    QVector<CCourse> getAllCourses() const;

    // Функція фільтрації курсів за параметрами
    QVector<CCourse> getFilteredCourses(const QString& lang, const QString& lvl, const QString& teach, bool bShowOnline, bool bShowOffline, double price);

    // Сортування (використовується метод вставки)
    void sortByPrice(Qt::SortOrder order);
    void sortByLevel(Qt::SortOrder order);

    // Робота з адресами
    void addAddress(const QString& sAddress);
    QSet<QString> getAllAddresses() const;

    // Робота з клієнтами та реєстрацією
    bool registerUserForCourse(const QString& sClientName, const QString& sCourseUUID);
    QStringList getAllClients() const;
    QVector<CCourse> getCoursesForClient(const QString& sClientName) const;
};

#endif // CLANGUAGESCHOOL_H
