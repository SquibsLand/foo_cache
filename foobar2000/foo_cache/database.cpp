#include "stdafx.h"
#include "database.h"

namespace CacheDatabase {
	sqlite3* db = nullptr;

	bool open(pfc::string8 filename) {
		pfc::string8 path; filesystem::g_get_native_path(filename, path);
		console::info(path);
		int state = sqlite3_open(path, &db);
		if (state != SQLITE_OK) {
			console::info("Failed to open");
			console::formatter() << state;
			db = nullptr;
			return false;
		}
		return true;
	}

	void close() {
		if (db) {
			sqlite3_close(db);
			db = nullptr;
		}
	}

	bool execute(const char* sql, int (*callback)(void*, int, char**, char**), char** error) {
		int rc = sqlite3_exec(
			db,
			sql,
			callback,
			nullptr,
			error
		);
		if (rc != SQLITE_OK) {
			console::info("SQL Error on execute");
			if (error && *error) {
				console::formatter() << *error;
				sqlite3_free(*error);
				*error = nullptr;
			}
			return false;
		}
		return true;
	}
	const String tableSQL() {
		String sql = "CREATE TABLE IF NOT EXISTS Cache";
		for (size_t i = 0; i < columns.size(); ++i) {
			sql << "    ";
			sql << columns[i].name;
			sql << " ";
			sql << columns[i].type;

			if (i + 1 < columns.size())
				sql += ",";

			sql += "\n";
		}
		return sql;
	}
	bool create() {
		if (db == nullptr) return false;
		
		return execute(tableSQL());
	}
	bool init() {
		bool opened = open(Paths::getCacheDatabase());
		if (!opened) {
			console::info("Failed to open");
			return false;
		}
		if (db == nullptr) {
			console::info("Database is null");
			return false;
		}
		return create();

	}

	
}