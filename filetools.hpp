#ifndef FILETOOLS_H
#define FILETOOLS_H

#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

namespace filetools
{

    class FileTools
    {
    public:
        FileTools() : data(nullptr), size(0) {}

        FileTools(FileTools &f)
        {
            Reset();
            this->size = f.size;
            this->data = new unsigned char[f.size];
            for (int i = 0; i < size; i++)
            {
                this->data[i] = f.data[i];
            }
        }

        FileTools(FileTools &&f)
        {
            Reset();
            // std::cout<<"move constructor"<<std::endl;
            this->size = f.size;
            this->data = f.data;
            if (f.data != 0)
                f.data = nullptr;
        }

        FileTools &operator=(FileTools &f)
        {
            Reset();
            // std::cout<<"copy assignment"<<std::endl;
            this->size = f.size;
            this->data = new unsigned char[f.size];
            for (int i = 0; i < size; i++)
            {
                this->data[i] = f.data[i];
            }
            return *this;
        }

        FileTools &operator=(FileTools &&f)
        {
            Reset();
            // std::cout<<"move assignment"<<std::endl;
            this->size = f.size;
            this->data = f.data;
            f.data = nullptr;
            return *this;
        }

        bool Load(const char *filename)
        {
            FILE *fp = fopen(filename, "rb");
            if (!fp)
            {
                std::cerr << "Cannot open file " << filename << " " << std::endl;
                return false;
            }
            fseek(fp, 0, SEEK_END);
            size = ftell(fp);
            data = new unsigned char[size];
            rewind(fp);
            fread(data, sizeof(unsigned char), size, fp);
            fclose(fp);
            return true;
        }

        std::vector<std::string> ToLines()
        {
            std::vector<std::string> lines;
            if (nullptr == this->data || size == 0)
            {
                std::cout << "ByLines:No file data loaded or file is empty." << std::endl;
                return lines;
            }
            std::string line = "";
            int line_num = 0;
            size_t p_e = 0;
            while (p_e <= size)
            {
                if (data[p_e] != 0xa && data[p_e] != 0xd && p_e != size)
                    line.push_back(data[p_e]);
                else
                {
                    if (line != "")
                    {
                        lines.push_back(line);
                        line_num++;
                    }
                    line = "";
                }
                p_e++;
            }
            return lines;
        }

        std::vector<std::string> Split(const std::string &src, const unsigned char seperator = ' ')
        {
            const char *ptr = src.c_str();
            size_t len = src.length();
            size_t index = 0;
            std::string word = "";
            std::vector<std::string> dst;
            while (index <= len)
            {
                if (ptr[index] != seperator && index != len)
                    word.push_back(ptr[index]);
                else
                {
                    dst.push_back(word);
                    word = "";
                }
                index++;
            }
            return dst;
        }

        std::vector<float> ToFloatArray(const std::vector<std::string> &src)
        {
            size_t len = src.size();
            size_t index = 0;
            std::vector<float> dst;
            while (index < len)
            {
                dst.push_back(atof(src[index++].c_str()));
            }
            return dst;
        }

        std::vector<int> ToIntegerArray(const std::vector<std::string> &src)
        {
            size_t len = src.size();
            size_t index = 0;
            std::vector<int> dst;
            while (index < len)
            {
                dst.push_back(atoi(src[index++].c_str()));
            }
            return dst;
        }

        void Reset()
        {
            if (data)
            {
                free(data);
                data = nullptr;
            }
            size = 0;
        }

        unsigned char *RawData() { return data; }
        size_t GetSize() { return size; }

        ~FileTools()
        {
            if (!data)
                delete[] data;
        }

    private:
        unsigned char *data;
        size_t size;
    };

}

#endif  // FILETOOLS_H
