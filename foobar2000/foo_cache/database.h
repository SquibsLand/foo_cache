#pragma once
#include <SDK/foobar2000.h>
#include "sqlite3.h"
#include <array>

namespace CacheDatabase
{
    struct Column {
        const char* name;
        const char* type;
    };
    struct ColumnValue {
        std::string name;
        std::string value;
    };
    using Columns = std::array<Column, 5>;
    using CacheRow = std::unordered_map<std::string, std::string>;

    inline constexpr Columns columns = {{
		{"SourcePath", "TEXT PRIMARY KEY"},
		{"CachePath", "TEXT NOT NULL"},
		{"LastSeen", "INTEGER"},
		{"LastPlayed", "INTEGER"},
		{"Status", "INTEGER"}
	}};


    
    extern sqlite3* db;

    bool init();
    bool open(String filename);
    void close();

    bool execute(const char* sql, int (*callback)(void*, int, char**, char**) = nullptr, char** error = nullptr);
    
    bool create();
    
    sqlite3* get();
}