#include <print>
#include <cstdlib>
#include <sstream>
#include <iostream>
#include <vector>
#include <cstddef>
#include <exception>
class Matrix {
public:
    using matrix_row_t = std::vector<double>;
    using matrix_t = std::vector<matrix_row_t>;


    auto print() -> void;
    auto print(  std::size_t row_index, std::size_t col_index ) -> void;

    auto print_row( std::size_t index ) -> void;
    auto print_col(  std::size_t index ) -> void;

    auto read() -> void;

    // TODO: Implement matrix multiplication

private:
    matrix_t m_matrix{};
};

auto Matrix::read() -> void {
    std::size_t row_count{};
    std::size_t column_count{};

    std::print("Enter the number of rows: ");
    std::cin >> row_count;

    std::print("Enter the number of columns: ");
    std::cin >> column_count;

    std::string line{};
    std::string separator{};
    m_matrix.resize(row_count, matrix_row_t(column_count));
    
    for (std::size_t i{}; i < row_count; ++i) {
        std::print("Row: {}. Enter {} elements split by '{}': ", i + 1, column_count, separator);
        std::getline(std::cin >> std::ws, line);
        
        std::size_t col_index{};
        std::stringstream ss{ line };
        while (ss.good()) {
            ss >> m_matrix[i][col_index++];
        }
    }

    std::print("\nMatrix read successfully:\n");
    print();
    std::println();
}

auto Matrix::print() -> void {
    for (const auto& row : m_matrix) {
        print_row(&row - &m_matrix[0] + 1);
    }
}

auto Matrix::print_col( std::size_t index ) -> void {
    if (m_matrix.empty() || index > m_matrix[0].size()) {
        throw std::out_of_range("Column index is out of range");
    }

    // Print with 2 decimals
    std::cout.setf(std::ios::fixed);
    std::cout.precision(2);

    for (const auto& row : m_matrix) {
        std::cout << "| " << row[index - 1] << " |\n";
    }
}

auto Matrix::print_row( std::size_t index ) -> void {
    if (m_matrix.empty() || index > m_matrix.size()) {
        throw std::out_of_range("Column index is out of range");
    }

    auto& row{ m_matrix[index - 1] };

    // Print with 2 decimals
    std::cout.setf(std::ios::fixed);
    std::cout.precision(2);

    std::cout << "| ";
    for (const auto& element : row) {
        std::cout << element << " ";
    }

    std::cout << " |\n";
}

auto usage() -> void {
    std::println("Usage: \n    ./main \nProgram expects no argments");
}

auto main(int argc, char**) -> int {
    if (argc != 1) {
        usage();
        return EXIT_FAILURE;
    }

    Matrix mata{};
    Matrix matb{};

    mata.read();
    
    std::println("Printing column 2 of the matrix:");
    mata.print_col(2);

    std::println("Printing column 3 of the matrix:");
    mata.print_col(3);

    std::println("Matrix multiplication app\n");
    return EXIT_SUCCESS;
}