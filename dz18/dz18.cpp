#include <cstdio>
#include <iostream>
#include <cstring>

using namespace std;
void checkOtherFile(FILE* file1, FILE* file2, FILE* file3)
{
    if (file1 != nullptr) fclose(file1);
    if (file2 != nullptr) fclose(file2);
    if (file3 != nullptr) fclose(file3);
}
int isOpen(FILE* mainFile, FILE* newFile, FILE* copiedFile1, FILE* copiedFile2)
{
    if (mainFile == nullptr)
    {
        std::cout << "Error opening main file!\n";
        checkOtherFile(newFile, copiedFile1, copiedFile2);
        return -1;
    }
    if (newFile == nullptr)
    {
        std::cout << "Error opening new file!\n";
        checkOtherFile(mainFile, copiedFile1, copiedFile2);
        return -1;
    }
    if (copiedFile1 == nullptr)
    {
        std::cout << "Error opening copied file 1!\n";
        checkOtherFile(mainFile, newFile, copiedFile2);
        return -1;
    }
    if (copiedFile2 == nullptr)
    {
        std::cout << "Error opening copied file 2!\n";
        checkOtherFile(mainFile, newFile, copiedFile1);
        return -1;
    }
    return 0;
}

// 1
int main()
{
    FILE* mainFile = nullptr;
    FILE* newFile = nullptr;
    FILE* copiedFile1 = nullptr;
    FILE* copiedFile2 = nullptr;

    char word[999];
    char a[999];
    char lines[1000][256];
    int count{0};


    fopen_s(&mainFile, "mainFile.txt", "r");
    fopen_s(&newFile, "newFile.txt", "w");
    fopen_s(&copiedFile1, "copiedFile1.txt", "w");
    fopen_s(&copiedFile2, "copiedFile2.txt", "w");

    // Checks if file is open
    if (isOpen(mainFile, newFile, copiedFile1, copiedFile2) != 0) return -1;


    // Task 1
    while (fscanf_s(mainFile, "%999s", word, 999) == 1)
    {
        if (strlen(word) <= 7)
        {
            fprintf(newFile, "%s\n", word);
            std::cout << word << std::endl;
        }
    }
    // Task 1 end


    // Task 2
    rewind(mainFile);
    while (fgets(a, 999, mainFile)) fprintf(copiedFile1, "%s", a);
    // Task 2 end

    // Task 3
    rewind(mainFile);
    while (fgets(lines[count], sizeof(lines[count]), mainFile)) ++count;
    for (int i = count - 1; i >= 0; --i) fputs(lines[i], copiedFile2);
    // Task 3 end

    fclose(mainFile);
    fclose(newFile);
    fclose(copiedFile1);
    fclose(copiedFile2);
}