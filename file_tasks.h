#ifndef FILE_TASKS_H_
#define FILE_TASKS_H_

#include <string>
#include <vector>

struct Toy {
  static constexpr int kNameSize = 50;

  char name[kNameSize];
  int price;
  int min_age;
  int max_age;
};

class FileTasks {
 public:
  FileTasks() = delete;

  static void FillBinaryFileWithRandomNumbers(const std::string& file_path,
                                              int count, int min_value,
                                              int max_value);
  static void PrintBinaryNumbersFile(const std::string& file_path);
  static int FindMaxAbsAtOddPositions(const std::string& file_path);

  static std::vector<std::vector<int>> ReadMatrixFromBinaryFile(
      const std::string& file_path, int matrix_size);
  static void PrintMatrix(const std::vector<std::vector<int>>& matrix);
  static int FindColumnWithMostMultiplesOfIndexSum(
      const std::vector<std::vector<int>>& matrix);

  static void FillToysFile(const std::string& file_path);
  static void PrintToysFile(const std::string& file_path);
  static std::vector<std::string> FindToyNamesForAgeRange(
      const std::string& file_path, int range_start_age, int range_end_age);

  static void FillTextFileWithNumbersOnePerLine(const std::string& file_path,
                                                int count, int min_value,
                                                int max_value);
  static double CalculateAverage(const std::string& file_path);

  static void FillTextFileWithNumbersInRows(const std::string& file_path,
                                            int row_count,
                                            int numbers_per_row, int min_value,
                                            int max_value);
  static long long CalculateOddNumbersProduct(const std::string& file_path);

  static void FillTextFileWithSampleLines(const std::string& file_path);
  static void PrintTextFile(const std::string& file_path);
  static void CopyLinesWithoutLetters(const std::string& input_file_path,
                                      const std::string& output_file_path);

 private:
  static int GenerateRandomNumber(int min_value, int max_value);
  static bool ContainsLetter(const std::string& line);
};

#endif