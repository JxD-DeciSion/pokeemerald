#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>
#include "preproc.h"
#include "string_parser.h"
#include "translate.h"

Translator g_translator;

// Encodes a quoted string from a table.
static std::string Encode(std::string line, const std::string& path, int lineNum)
{
    unsigned char s[kMaxStringLength];
    int length = 0;
    long size = line.length();

    line.push_back('\0');

    try
    {
        StringParser stringParser(&line[0], size);
        stringParser.ParseString(0, s, length);
    }
    catch (std::runtime_error& e)
    {
        FATAL_ERROR("%s:%d: error: %s\n", path.c_str(), lineNum, e.what());
    }

    return std::string(reinterpret_cast<char*>(s), length);
}

void Translator::Load(const std::string& path)
{
    m_active = true;

    std::ifstream file(path);
    std::string line, label, text;
    bool haveText = false;
    int lineNum = 0;

    if (!file)
        FATAL_ERROR("Failed to open \"%s\" for reading.\n", path.c_str());

    while (std::getline(file, line))
    {
        lineNum++;

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        if (line.empty() || line[0] == '#')
            continue;

        std::string key = line.substr(0, 3);
        std::string value = line.length() > 3 ? line.substr(3) : std::string();

        if (key == "AT " && !haveText)
        {
            label = value;
        }
        else if (key == "EN " && !haveText)
        {
            text = Encode(value, path, lineNum);
            haveText = true;
        }
        else if (key == "DE " && haveText)
        {
            std::string translation = Encode(value, path, lineNum);

            if (label.empty())
                m_texts[text] = translation;
            else
                m_labelTexts[label + '\n' + text] = translation;

            label.clear();
            haveText = false;
        }
        else
        {
            FATAL_ERROR("%s:%d: error: expected AT, EN and DE lines in this order\n", path.c_str(), lineNum);
        }
    }

    if (haveText)
        FATAL_ERROR("%s:%d: error: translation missing at end of file\n", path.c_str(), lineNum);
}

void Translator::OpenReport(const char* path)
{
    m_report = std::fopen(path, "w");

    if (m_report == nullptr)
        FATAL_ERROR("Failed to open \"%s\" for writing.\n", path);
}

std::string Translator::Translate(const std::string& text, const std::string& source,
                                  const std::string& label, int index)
{
    std::string place = label + '#' + std::to_string(index);
    auto found = m_labelTexts.find(place + '\n' + text);
    bool translated = found != m_labelTexts.end();

    if (!translated)
    {
        found = m_texts.find(text);
        translated = found != m_texts.end();
    }

    if (m_report != nullptr)
        std::fprintf(m_report, "%c\t%s\t%s\n", translated ? '+' : '-', place.c_str(), source.c_str());

    return translated ? found->second : text;
}

std::string Translator::FindBinary(const std::string& label) const
{
    if (m_binaryRoot.empty() || label.empty())
        return "";

    std::string path = m_binaryRoot + "/" + label + ".bin";
    std::FILE* file = std::fopen(path.c_str(), "rb");

    if (file == nullptr)
        return "";

    std::fclose(file);
    return path;
}
