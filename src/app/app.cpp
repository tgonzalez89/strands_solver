#include "app.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

constexpr int MIN_WORD_LEN = 4;

std::vector<std::string> load_dict(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file)
    {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    std::vector<std::string> words;
    std::string line;

    while (std::getline(file, line))
    {
        if (line.length() >= MIN_WORD_LEN)
        {
            words.push_back(std::move(line));
        }
    }
    return words;
}

constexpr int ROWS = 8;
constexpr int COLS = 6;

std::vector<std::vector<char>> load_board(const std::string &filename)
{
    std::ifstream file(filename);
    if (!file)
    {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    std::vector<std::vector<char>> grid;
    std::string line;
    int rowCount = 0;

    while (std::getline(file, line))
    {
        if (line.size() != COLS)
        {
            throw std::runtime_error("Line " + std::to_string(rowCount + 1) + " does not have exactly " +
                                     std::to_string(COLS) + " characters");
        }

        std::vector<char> row(line.begin(), line.end());
        grid.push_back(std::move(row));
        ++rowCount;
    }

    if (rowCount != ROWS)
    {
        throw std::runtime_error("File does not contain exactly " + std::to_string(ROWS) + " lines");
    }

    return grid;
}

constexpr int ALPHABET_SIZE = 26;

struct TrieNode
{
    bool is_word = false;
    std::array<std::unique_ptr<TrieNode>, ALPHABET_SIZE> children{};
};

void print_trie(const TrieNode &node, const std::string &prefix)
{
    if (node.is_word)
    {
        std::cout << prefix << "\n";
    }
    for (std::size_t i = 0; i < ALPHABET_SIZE; ++i)
    {
        if (node.children.at(i))
        {
            const char next_char = static_cast<char>('a' + i);
            print_trie(*node.children.at(i), prefix + next_char);
        }
    }
}

void insert_word(TrieNode &root, const std::string &word)
{
    TrieNode *node = &root;
    for (const auto &letter : word)
    {
        // std::cout << "Inserting letter: " << letter << "\n";
        const auto index = static_cast<std::size_t>(letter - 'a');
        if (!node->children.at(index))
        {
            node->children.at(index) = std::make_unique<TrieNode>();
        }
        node = node->children.at(index).get();
    }
    node->is_word = true;
}

void print_path(const std::vector<std::pair<int, int>> &path, const std::vector<std::vector<char>> &board)
{
    for (const auto &coord : path)
    {
        std::cout << "(" << coord.first << ", " << coord.second << ") ";
    }
    std::cout << "-> ";
    for (const auto &coord : path)
    {
        std::cout << board.at(static_cast<std::size_t>(coord.first)).at(static_cast<std::size_t>(coord.second));
    }
    std::cout << "\n" << std::flush;
}

void search_word(const std::pair<int, int> &coord, const std::vector<std::vector<char>> &board,
                 const TrieNode *current_node, std::vector<std::pair<int, int>> &path)
{
    path.push_back(coord);
    // std::cout << "Visiting " <<
    // board.at(static_cast<std::size_t>(coord.first)).at(static_cast<std::size_t>(coord.second))
    //           << "\n";
    if (current_node->is_word)
    {
        print_path(path, board);
    }
    for (int row_offset = -1; row_offset <= 1; ++row_offset)
    {
        for (int col_offset = -1; col_offset <= 1; ++col_offset)
        {
            if (row_offset == 0 && col_offset == 0)
            {
                continue;
            }
            const std::pair<int, int> new_coord{coord.first + row_offset, coord.second + col_offset};
            if (new_coord.first < 0 || new_coord.second < 0 || new_coord.first >= ROWS || new_coord.second >= COLS ||
                std::find(path.begin(), path.end(), new_coord) != path.end())
            {
                continue;
            }
            const auto next_letter =
                board.at(static_cast<std::size_t>(new_coord.first)).at(static_cast<std::size_t>(new_coord.second));
            const auto next_index = static_cast<std::size_t>(next_letter - 'a');
            if (current_node->children.at(next_index))
            {
                const auto *next_node = current_node->children.at(next_index).get();
                search_word(new_coord, board, next_node, path);
            }
        }
    }
    path.pop_back();
}

namespace app
{

void run()
{
    auto words = load_dict("words_alpha.txt");
    // for (const auto &word : words)
    // {
    //     std::cout << word << '\n';
    // }

    auto board = load_board("board.txt");
    // for (const auto &row : board)
    // {
    //     for (const auto &chr : row)
    //     {
    //         std::cout << chr;
    //     }
    //     std::cout << '\n';
    // }

    TrieNode root;
    for (const auto &word : words)
    {
        // std::cout << "Inserting word: " << word << " len: " << word.length() << "\n";
        insert_word(root, word);
    }
    // print_trie(root, "");

    for (int i = 0; i < ROWS; ++i)
    {
        for (int j = 0; j < COLS; ++j)
        {
            // std::cout << "Starting search from (" << i << ", " << j << ")\n";
            const auto starting_letter = board.at(static_cast<std::size_t>(i)).at(static_cast<std::size_t>(j));
            const auto starting_index = static_cast<std::size_t>(starting_letter - 'a');
            if (root.children.at(starting_index))
            {
                const auto *starting_node = root.children.at(starting_index).get();
                std::vector<std::pair<int, int>> path;
                const std::pair<int, int> starting_coord{i, j};
                search_word(starting_coord, board, starting_node, path);
            }
            // std::cout << "\n";
        }
    }
}

} // namespace app
