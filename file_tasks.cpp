#include "file_tasks.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <random>

namespace {

constexpr const char* kToyNames[] = {
    "Мяч",    "Кубики", "Конструктор", "Кукла", "Пазл",
    "Погремушка", "Машинка", "Робот",  "Юла",   "Мозаика"};

constexpr int kToyCount = 8;
constexpr int kMinPrice = 100;
constexpr int kMaxPrice = 2000;
constexpr int kMaxMinAge = 8;
constexpr int kMaxAgeSpan = 6;

Toy MakeToy(const std::string& name, int price, int min_age, int max_age) {
  Toy toy{};
  std::strncpy(toy.name, name.c_str(), Toy::kNameSize - 1);
  toy.price = price;
  toy.min_age = min_age;
  toy.max_age = max_age;
  return toy;
}

bool IsCyrillicLetter(unsigned char lead_byte, unsigned char next_byte) {
  if (lead_byte == 0xD0) {
    return next_byte == 0x81 || (next_byte >= 0x90 && next_byte <= 0xBF);
  }
  if (lead_byte == 0xD1) {
    return next_byte == 0x91 || (next_byte >= 0x80 && next_byte <= 0x8F);
  }
  return false;
}

}

int FileTasks::GenerateRandomNumber(int min_value, int max_value) {
  static std::mt19937 random_engine(std::random_device{}());
  std::uniform_int_distribution<int> distribution(min_value, max_value);
  return distribution(random_engine);
}

bool FileTasks::ContainsLetter(const std::string& line) {
  for (std::size_t i = 0; i < line.size(); ++i) {
    unsigned char current_byte = static_cast<unsigned char>(line[i]);
    if (std::isalpha(current_byte)) {
      return true;
    }
    if (i + 1 < line.size() &&
        IsCyrillicLetter(current_byte,
                         static_cast<unsigned char>(line[i + 1]))) {
      return true;
    }
  }
  return false;
}

void FileTasks::FillBinaryFileWithRandomNumbers(const std::string& file_path,
                                                int count, int min_value,
                                                int max_value) {
  std::ofstream output(file_path, std::ios::binary);
  int number = 0;
  for (int i = 0; i < count; ++i) {
    number = GenerateRandomNumber(min_value, max_value);
    output.write(reinterpret_cast<const char*>(&number), sizeof(number));
  }
}

void FileTasks::PrintBinaryNumbersFile(const std::string& file_path) {
  std::ifstream input(file_path, std::ios::binary);
  int number = 0;
  while (input.read(reinterpret_cast<char*>(&number), sizeof(number))) {
    std::cout << number << ' ';
  }
  std::cout << '\n';
}

int FileTasks::FindMaxAbsAtOddPositions(const std::string& file_path) {
  std::ifstream input(file_path, std::ios::binary);
  int number = 0;
  int position = 1;
  int max_abs_value = 0;
  while (input.read(reinterpret_cast<char*>(&number), sizeof(number))) {
    if (position % 2 == 1) {
      max_abs_value = std::max(max_abs_value, std::abs(number));
    }
    ++position;
  }
  return max_abs_value;
}

std::vector<std::vector<int>> FileTasks::ReadMatrixFromBinaryFile(
    const std::string& file_path, int matrix_size) {
  std::vector<std::vector<int>> matrix(matrix_size,
                                       std::vector<int>(matrix_size, 0));
  std::ifstream input(file_path, std::ios::binary);
  int number = 0;
  for (int row = 0; row < matrix_size; ++row) {
    for (int column = 0; column < matrix_size; ++column) {
      if (!input.read(reinterpret_cast<char*>(&number), sizeof(number))) {
        return matrix;
      }
      matrix[row][column] = number;
    }
  }
  return matrix;
}

void FileTasks::PrintMatrix(const std::vector<std::vector<int>>& matrix) {
  for (const std::vector<int>& row : matrix) {
    for (int value : row) {
      std::cout << value << '\t';
    }
    std::cout << '\n';
  }
}

int FileTasks::FindColumnWithMostMultiplesOfIndexSum(
    const std::vector<std::vector<int>>& matrix) {
  int matrix_size = static_cast<int>(matrix.size());
  int best_column_number = 1;
  int best_multiples_count = -1;
  int multiples_count = 0;
  int index_sum = 0;
  for (int column_number = 1; column_number <= matrix_size; ++column_number) {
    multiples_count = 0;
    for (int row_number = 1; row_number <= matrix_size; ++row_number) {
      index_sum = row_number + column_number;
      if (matrix[row_number - 1][column_number - 1] % index_sum == 0) {
        ++multiples_count;
      }
    }
    if (multiples_count > best_multiples_count) {
      best_multiples_count = multiples_count;
      best_column_number = column_number;
    }
  }
  return best_column_number;
}

void FileTasks::FillToysFile(const std::string& file_path) {
  const int name_count = static_cast<int>(std::size(kToyNames));
  std::ofstream output(file_path, std::ios::binary);
  int name_index = 0;
  int price = 0;
  int min_age = 0;
  int max_age = 0;
  Toy toy = {};
  for (int i = 0; i < kToyCount; ++i) {
    name_index = GenerateRandomNumber(0, name_count - 1);
    price = GenerateRandomNumber(kMinPrice, kMaxPrice);
    min_age = GenerateRandomNumber(0, kMaxMinAge);
    max_age = min_age + GenerateRandomNumber(1, kMaxAgeSpan);
    toy = MakeToy(kToyNames[name_index], price, min_age, max_age);
    output.write(reinterpret_cast<const char*>(&toy), sizeof(toy));
  }
}

void FileTasks::PrintToysFile(const std::string& file_path) {
  std::ifstream input(file_path, std::ios::binary);
  Toy toy;
  while (input.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    std::cout << "  " << toy.name << ", цена: " << toy.price
              << " руб., возраст: " << toy.min_age << "-" << toy.max_age
              << '\n';
  }
}

std::vector<std::string> FileTasks::FindToyNamesForAgeRange(
    const std::string& file_path, int range_start_age, int range_end_age) {
  std::vector<std::string> toy_names;
  std::ifstream input(file_path, std::ios::binary);
  Toy toy;
  while (input.read(reinterpret_cast<char*>(&toy), sizeof(toy))) {
    if (toy.min_age <= range_start_age && toy.max_age >= range_end_age) {
      toy_names.push_back(toy.name);
    }
  }
  return toy_names;
}

void FileTasks::FillTextFileWithNumbersOnePerLine(const std::string& file_path,
                                                  int count, int min_value,
                                                  int max_value) {
  std::ofstream output(file_path);
  for (int i = 0; i < count; ++i) {
    output << GenerateRandomNumber(min_value, max_value) << '\n';
  }
}

double FileTasks::CalculateAverage(const std::string& file_path) {
  std::ifstream input(file_path);
  long long sum = 0;
  int count = 0;
  int number = 0;
  while (input >> number) {
    sum += number;
    ++count;
  }
  if (count == 0) {
    return 0.0;
  }
  return static_cast<double>(sum) / count;
}

void FileTasks::FillTextFileWithNumbersInRows(const std::string& file_path,
                                              int row_count,
                                              int numbers_per_row,
                                              int min_value, int max_value) {
  std::ofstream output(file_path);
  for (int row = 0; row < row_count; ++row) {
    for (int i = 0; i < numbers_per_row; ++i) {
      if (i > 0) {
        output << ' ';
      }
      output << GenerateRandomNumber(min_value, max_value);
    }
    output << '\n';
  }
}

long long FileTasks::CalculateOddNumbersProduct(const std::string& file_path) {
  std::ifstream input(file_path);
  long long product = 1;
  int number = 0;
  while (input >> number) {
    if (number % 2 != 0) {
      product *= number;
    }
  }
  return product;
}

void FileTasks::FillTextFileWithSampleLines(const std::string& file_path) {
  std::ofstream output(file_path);
  output << "Привет, мир!\n"
         << "12345\n"
         << "Hello world\n"
         << "!!! --- ???\n"
         << "2026-12-02\n"
         << "Смесь abc 123\n";
}

void FileTasks::PrintTextFile(const std::string& file_path) {
  std::ifstream input(file_path);
  std::string line;
  while (std::getline(input, line)) {
    std::cout << "  " << line << '\n';
  }
}

void FileTasks::CopyLinesWithoutLetters(const std::string& input_file_path,
                                        const std::string& output_file_path) {
  std::ifstream input(input_file_path);
  std::ofstream output(output_file_path);
  std::string line;
  while (std::getline(input, line)) {
    if (!ContainsLetter(line)) {
      output << line << '\n';
    }
  }
}