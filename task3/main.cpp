#include <iostream>
#include <clocale>
#include <string>
#include <cassert>

#include "LinkedList.h"

using namespace std;

static void testEmptyList() {
    LinkedList<int> list;
    assert(list.size() == 0);
    assert(list.empty() == true);
    cout << "testEmptyList пройден\n";
}

static void testPushBack() {
    LinkedList<int> list;
    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);

    assert(list.size() == 3);
    assert(list.front() == 10);
    assert(list.back() == 30);
    cout << "testPushBack пройден\n";
}

static void testPushFront() {
    LinkedList<int> list;
    list.pushFront(30);
    list.pushFront(20);
    list.pushFront(10);

    assert(list.size() == 3);
    assert(list.front() == 10);
    assert(list.back() == 30);
    cout << "testPushFront пройден\n";
}

static void testPopFront() {
    LinkedList<int> list;
    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);

    list.popFront();
    assert(list.size() == 2);
    assert(list.front() == 20);

    list.popFront();
    assert(list.size() == 1);
    assert(list.front() == 30);

    list.popFront();
    assert(list.empty() == true);
    cout << "testPopFront пройден\n";
}

static void testPopBack() {
    LinkedList<int> list;
    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);

    list.popBack();
    assert(list.size() == 2);
    assert(list.back() == 20);

    list.popBack();
    assert(list.size() == 1);
    assert(list.back() == 10);

    list.popBack();
    assert(list.empty() == true);
    cout << "testPopBack пройден\n";
}

static void testStringList() {
    LinkedList<string> list;
    list.pushBack("first");
    list.pushBack("second");
    list.pushBack("third");

    assert(list.size() == 3);
    assert(list.front() == "first");
    assert(list.back() == "third");

    list.popFront();
    assert(list.front() == "second");

    list.pushFront("new_first");
    assert(list.front() == "new_first");
    assert(list.size() == 3);

    cout << "testStringList пройден\n";
}

static void testIterators() {
    LinkedList<int> list;
    for (int i = 1; i <= 5; i++) {
        list.pushBack(i);
    }

    int expected = 1;
    for (LinkedList<int>::Iterator it = list.begin(); it != list.end(); ++it) {
        assert(*it == expected);
        expected++;
    }

    LinkedList<int>::Iterator it = list.begin();
    ++it;
    ++it;
    --it;
    assert(*it == 2);

    cout << "testIterators пройден\n";
}

static void testCopyConstructor() {
    LinkedList<int> original;
    original.pushBack(1);
    original.pushBack(2);
    original.pushBack(3);

    LinkedList<int> copy(original);

    assert(copy.size() == 3);
    assert(copy.front() == 1);
    assert(copy.back() == 3);

    original.popFront();
    assert(original.size() == 2);
    assert(copy.size() == 3);

    cout << "testCopyConstructor пройден\n";
}

static void testAssignmentOperator() {
    LinkedList<int> list1;
    list1.pushBack(10);
    list1.pushBack(20);

    LinkedList<int> list2;
    list2 = list1;

    assert(list2.size() == 2);
    assert(list2.front() == 10);
    assert(list2.back() == 20);

    cout << "testAssignmentOperator пройден\n";
}

static void testInsert() {
    LinkedList<int> list;
    list.pushBack(10);
    list.pushBack(30);

    LinkedList<int>::Iterator it = list.begin();
    ++it;
    list.insert(it, 20);

    assert(list.size() == 3);

    int expected[] = { 10, 20, 30 };
    int index = 0;
    for (LinkedList<int>::Iterator iter = list.begin(); iter != list.end(); ++iter) {
        assert(*iter == expected[index]);
        index++;
    }

    cout << "testInsert пройден\n";
}

static void demonstrateWithInt() {
    cout << "\n=== Демонстрация работы с int ===\n";
    LinkedList<int> numbers;

    cout << "Добавление элементов: 5, 10, 15, 20\n";
    numbers.pushBack(5);
    numbers.pushBack(10);
    numbers.pushBack(15);
    numbers.pushBack(20);

    cout << "Размер списка: " << numbers.size() << endl;
    cout << "Первый элемент: " << numbers.front() << endl;
    cout << "Последний элемент: " << numbers.back() << endl;

    cout << "Все элементы: ";
    for (LinkedList<int>::Iterator it = numbers.begin(); it != numbers.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    cout << "Удаление первого элемента\n";
    numbers.popFront();
    cout << "Первый элемент после удаления: " << numbers.front() << endl;

    cout << "Удаление последнего элемента\n";
    numbers.popBack();
    cout << "Последний элемент после удаления: " << numbers.back() << endl;
}

static void demonstrateWithString() {
    cout << "\n=== Демонстрация работы с string ===\n";
    LinkedList<string> words;

    cout << "Добавление слов: Hello, World, C++, Template\n";
    words.pushBack("Hello");
    words.pushBack("World");
    words.pushBack("C++");
    words.pushBack("Template");

    cout << "Размер списка: " << words.size() << endl;
    cout << "Первый элемент: " << words.front() << endl;
    cout << "Последний элемент: " << words.back() << endl;

    cout << "Все элементы: ";
    for (LinkedList<string>::Iterator it = words.begin(); it != words.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    cout << "Добавление слова Start в начало\n";
    words.pushFront("Start");
    cout << "Первый элемент: " << words.front() << endl;

    cout << "Удаление последнего элемента\n";
    words.popBack();
    cout << "Последний элемент: " << words.back() << endl;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Двусвязный список - шаблонный класс\n";
    cout << "=====================================\n\n";

    cout << "Запуск юнит-тестов...\n";
    cout << "------------------------\n";

    testEmptyList();
    testPushBack();
    testPushFront();
    testPopFront();
    testPopBack();
    testStringList();
    testIterators();
    testCopyConstructor();
    testAssignmentOperator();
    testInsert();

    cout << "------------------------\n";
    cout << "Все тесты пройдены успешно!\n\n";

    demonstrateWithInt();
    demonstrateWithString();

    return 0;
}