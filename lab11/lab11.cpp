// lab11.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Rus");

    string n;
    cout << "Введите файл (с форматом): ";
    cin >> n;
    ifstream inputFile(n);

    if (!inputFile)
    {
        cout << "Ошибка открытия " << n << endl;
        return 1;
    }

    vector<string> words;
    string word;

    while (inputFile >> word)
    {
        words.push_back(word);
    }
    inputFile.close();

    if (words.empty())
    {
        cout << "Файл пуст\n";
        return 1;
    }

    vector<int> korCount(words.size(), 0);

    for (size_t i = 0; i < words.size(); i++)
    {
        for (size_t j = 0; j < words.size(); j++)
        {
            if (i == j) continue;
            if (words[j].compare(0, words[i].length(), words[i]) == 0)
            {
                korCount[i]++;
            }
        }
    }

    int Longest = -1;
    int mostImportantIndex = -1;
    int maxKorLenght = 0;
    int maxKorCount = 0;

    for (size_t i = 0; i < words.size(); i++)
    {
        if (korCount[i] > 0)
        {
            int len = words[i].length();
            if (len > maxKorLenght)
            {
                maxKorLenght = len;
                Longest = i;
            }
            if (korCount[i] > maxKorCount)
            {
                maxKorCount = korCount[i];
                mostImportantIndex = i;
            }
        }
    }

    ofstream out1("Вывод1.txt");
    if (Longest != -1)
    {
        out1 << words[Longest] << endl;
        for (const auto& w : words)
        {
            if (w != words[Longest] && w.compare(0, words[Longest].length(), words[Longest]) == 0)
            {
                out1 << w << " ";
            }
        }
    }

    else
    {
        out1 << "NO\n";
    }
    out1.close();

    ofstream out2("Вывод2.txt");
    if (mostImportantIndex != -1)
    {
        out2 << words[mostImportantIndex] << endl;
        out2 << korCount[mostImportantIndex];
    }

    else
    {
        out2 << "NO\n";
    }
    out2.close();

    cout << "Результаты записаны в Вывод1.txt и Вывод2.txt";

    return 0;
}

