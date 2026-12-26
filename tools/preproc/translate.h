#ifndef TRANSLATE_H
#define TRANSLATE_H

#include <cstdio>
#include <map>
#include <string>

// Replaces the game's English strings with translated ones while they are
// being converted, so that the source itself can stay in English.
// See german/README.md for the format of the tables.
class Translator
{
public:
    // Loads a table. Later tables take precedence over earlier ones.
    void Load(const std::string& path);

    // Writes every string that is seen, and what became of it, to a report.
    void OpenReport(const char* path);

    // Sets the directory with the files that replace the graphics of a symbol.
    void SetBinaryRoot(const std::string& path) { m_binaryRoot = path; }

    // Returns the path of <label>.bin in there, or an empty string.
    std::string FindBinary(const std::string& label) const;

    bool IsActive() const { return m_active; }

    // text is the encoded string, including its terminator if it has one.
    // label is the symbol it belongs to and index its position in there.
    // source is the text as it is written in the source file.
    std::string Translate(const std::string& text, const std::string& source,
                          const std::string& label, int index);

private:
    bool m_active = false;
    std::FILE* m_report = nullptr;
    std::string m_binaryRoot;
    std::map<std::string, std::string> m_texts;
    std::map<std::string, std::string> m_labelTexts;
};

extern Translator g_translator;

#endif // TRANSLATE_H
