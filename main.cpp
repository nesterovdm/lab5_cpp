#include <iostream>
#include <string>
#include <vector>

#include "file_tasks.h"

namespace {

constexpr char kTask1FilePath[] = "task1_numbers.bin";
constexpr char kTask2FilePath[] = "task2_matrix.bin";
constexpr char kTask3FilePath[] = "task3_toys.bin";
constexpr char kTask4FilePath[] = "task4_numbers.txt";
constexpr char kTask5FilePath[] = "task5_numbers.txt";
constexpr char kTask6InputFilePath[] = "task6_input.txt";
constexpr char kTask6OutputFilePath[] = "task6_output.txt";

constexpr int kExitChoice = 0;
constexpr int kMatrixSize = 5;
constexpr int kMatrixFileNumberCount = 20;

int ReadMenuChoice() {
  std::string line;
  while (true) {
    std::cout << "Номер задания: ";
    if (!std::getline(std::cin, line)) {
      return kExitChoice;
    }
    try {
      std::size_t parsed_length = 0;
      int choice = std::stoi(line, &parsed_length);
      if (parsed_length == line.size()) {
        return choice;
      }
    } catch (const std::exception&) {
    }
    std::cout << "Введите целое число.\n";
  }
}

void PrintMenu() {
  std::cout << "Выберите задание:\n"
            << "  1 - наибольший модуль компонент с нечётными номерами\n"
            << "  2 - столбец с max числом элементов, кратных сумме индексов\n"
            << "  3 - игрушки для детей четырёх-пяти лет\n"
            << "  4 - среднее арифметическое элементов\n"
            << "  5 - произведение нечётных элементов\n"
            << "  6 - строки без букв\n"
            << "  0 - выход\n";
}

void RunTask1() {
  FileTasks::FillBinaryFileWithRandomNumbers(kTask1FilePath, 11, -100, 100);
  std::cout << "Файл " << kTask1FilePath
            << " заполнен случайными числами:\n";
  FileTasks::PrintBinaryNumbersFile(kTask1FilePath);
  std::cout << "Наибольший модуль среди компонент с нечётными номерами: "
            << FileTasks::FindMaxAbsAtOddPositions(kTask1FilePath) << '\n';
}

void RunTask2() {
  FileTasks::FillBinaryFileWithRandomNumbers(kTask2FilePath,
                                             kMatrixFileNumberCount, 1, 50);
  std::cout << "Файл " << kTask2FilePath
            << " заполнен случайными числами:\n";
  FileTasks::PrintBinaryNumbersFile(kTask2FilePath);
  std::vector<std::vector<int>> matrix =
      FileTasks::ReadMatrixFromBinaryFile(kTask2FilePath, kMatrixSize);
  std::cout << "Матрица " << kMatrixSize << "x" << kMatrixSize
            << " (недостающие элементы равны нулю):\n";
  FileTasks::PrintMatrix(matrix);
  std::cout << "Столбец с максимальным количеством элементов, кратных сумме "
               "индексов: "
            << FileTasks::FindColumnWithMostMultiplesOfIndexSum(matrix)
            << '\n';
}

void RunTask3() {
  FileTasks::FillToysFile(kTask3FilePath);
  std::cout << "В файл " << kTask3FilePath << " записаны игрушки:\n";
  FileTasks::PrintToysFile(kTask3FilePath);
  std::cout << "Игрушки для детей четырёх-пяти лет:\n";
  for (const std::string& toy_name :
       FileTasks::FindToyNamesForAgeRange(kTask3FilePath, 4, 5)) {
    std::cout << "  " << toy_name << '\n';
  }
}

void RunTask4() {
  FileTasks::FillTextFileWithNumbersOnePerLine(kTask4FilePath, 10, -50, 50);
  std::cout << "Файл " << kTask4FilePath
            << " заполнен случайными числами:\n";
  FileTasks::PrintTextFile(kTask4FilePath);
  std::cout << "Среднее арифметическое элементов: "
            << FileTasks::CalculateAverage(kTask4FilePath) << '\n';
}

void RunTask5() {
  FileTasks::FillTextFileWithNumbersInRows(kTask5FilePath, 3, 4, -9, 9);
  std::cout << "Файл " << kTask5FilePath
            << " заполнен случайными числами:\n";
  FileTasks::PrintTextFile(kTask5FilePath);
  std::cout << "Произведение нечётных элементов: "
            << FileTasks::CalculateOddNumbersProduct(kTask5FilePath) << '\n';
}

void RunTask6() {
  FileTasks::FillTextFileWithSampleLines(kTask6InputFilePath);
  std::cout << "В файл " << kTask6InputFilePath << " записан текст:\n";
  FileTasks::PrintTextFile(kTask6InputFilePath);
  FileTasks::CopyLinesWithoutLetters(kTask6InputFilePath, kTask6OutputFilePath);
  std::cout << "В файл " << kTask6OutputFilePath
            << " записаны строки без букв:\n";
  FileTasks::PrintTextFile(kTask6OutputFilePath);
}

}

int main() {
  while (true) {
    PrintMenu();
    int choice = ReadMenuChoice();
    if (choice == kExitChoice) {
      break;
    }
    switch (choice) {
      case 1:
        RunTask1();
        break;
      case 2:
        RunTask2();
        break;
      case 3:
        RunTask3();
        break;
      case 4:
        RunTask4();
        break;
      case 5:
        RunTask5();
        break;
      case 6:
        RunTask6();
        break;
      default:
        std::cout << "Задания с таким номером нет.\n";
        break;
    }
    std::cout << '\n';
  }
  return 0;
}