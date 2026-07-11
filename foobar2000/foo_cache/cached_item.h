#pragma once
#include "stdafx.h"
#include "database.h"
#include <optional>

static struct MetadataField {
	const char* name;
	String fallback;
};

enum CacheStatus {
	Pending,
	Cached,
	Failed
};


static int64_t getUnixTime()
{
	return static_cast<int64_t>(std::time(nullptr));
}



class CachedItem {
private:
	String artist;
	String album;
	String title;
	String trackNumber;
	String extension;
	String cachePath;

	inline String getCachePath() {
		return Paths::joinPath(Paths::getCacheDirectory(), cachePath);
	}

	std::vector<MetadataField> fields =
	{
		{ "artist", "Unknown Artist" },
		{ "album", "Unknown Album" },
		{ "title", "" },
		{ "track number", "" }
	};
	inline String handleFallback(String value, String fallback) {
		if (value.empty()) {
			value = fallback;
		}
		return value;
	}
	
	inline String getParentPath(String path)
	{
		String result;

		if (!path || path.isEmpty())
			return result;

		const char* lastSlash = strrchr(path, '/');
		const char* lastBackslash = strrchr(path, '\\');

		const char* lastSeparator = lastSlash;

		if (lastBackslash && (!lastSeparator || lastBackslash > lastSeparator))
			lastSeparator = lastBackslash;

		if (lastSeparator)
		{
			result.set_string(path, lastSeparator - path);
		}

		return result;
	}

	inline String formatTitle(String path)
	{
		String result;

		if (!path || path.isEmpty())
			return result;

		const char* lastSlash = strrchr(path, '/');
		const char* lastBackslash = strrchr(path, '\\');

		const char* lastSeparator = lastSlash;

		if (lastBackslash && (!lastSeparator || lastBackslash > lastSeparator))
			lastSeparator = lastBackslash;

		if (lastSeparator)
			result = lastSeparator + 1;
		else
			result = path;

		return result;
	}

	inline void parseMetadata(const metadb_info_container::ptr& infoContainer)
	{
		if (infoContainer == nullptr)
			return;

		const file_info& info = infoContainer->info();

		for (const MetadataField& field : fields)
		{
			const char* value = info.meta_get(field.name, 0);

			String result = handleFallback(
				value ? String(value) : String(),
				field.fallback
			);

			if (strcmp(field.name, "artist") == 0)
				artist = result;
			else if (strcmp(field.name, "album") == 0)
				album = result;
			else if (strcmp(field.name, "title") == 0)
				title = result;
			else if (strcmp(field.name, "track number") == 0)
				trackNumber = result;
		}
	}
	inline String getExtension(const String& path)
	{
		const char* lastDot = strrchr(path.c_str(), '.');

		if (lastDot == nullptr)
			return "";

		const char* lastSlash = strrchr(path.c_str(), '\\');
		const char* lastForwardSlash = strrchr(path.c_str(), '/');

		if (lastSlash == nullptr || (lastForwardSlash != nullptr && lastForwardSlash > lastSlash))
			lastSlash = lastForwardSlash;

		if (lastSlash != nullptr && lastDot < lastSlash)
			return "";

		return String(lastDot + 1);
	}

	inline static Nullable<CacheDatabase::CacheRow> getExistingItem(String path) {
		if (CacheDatabase::db == nullptr) return std::nullopt;
		const char* sql =
			"SELECT * FROM Cache WHERE SourcePath = ?";
		sqlite3_stmt* stmt;

		if (sqlite3_prepare_v2(CacheDatabase::db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			console::formatter() << "Prepare failed: "
				<< sqlite3_errmsg(CacheDatabase::db);
			return std::nullopt;
		}

		if (sqlite3_bind_text(stmt, 1, path.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
		{
			sqlite3_finalize(stmt);
			return std::nullopt;
		}
		int rc = sqlite3_step(stmt);
		if (rc == SQLITE_ROW) {
			CacheDatabase::Columns columns = {};

			size_t index = 0;
			int columnCount = sqlite3_column_count(stmt);
			CacheDatabase::CacheRow row;

			for (int i = 0; i < columnCount; ++i) {
				const char* columnName = sqlite3_column_name(stmt, i);
				const char* value = reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));

				row[columnName] = value ? value : "";
			}
			sqlite3_finalize(stmt);
			return row;
		}
		else if (rc != SQLITE_DONE)
		{
			console::formatter() << path;
			console::formatter() << "Select failed: "
				<< sqlite3_errmsg(CacheDatabase::db);
			sqlite3_finalize(stmt);
			
		}
		sqlite3_finalize(stmt);
		return std::nullopt;

	}
	inline static CachedItem fromRow(CacheDatabase::CacheRow row) {
		return CachedItem(
			row["SourcePath"].c_str(),
			row["CachePath"].c_str(),
			row["LastSeen"].c_str(),
			row["LastPlayed"].c_str(),
			row["Status"].c_str());
	}

public:
	String sourcePath;
	String cacheDirectory;
	int64_t lastSeen;
	int64_t lastPlayed;
	CacheStatus status;

	inline String getPath(bool bypassExist = false) {
		if (bypassExist || cacheExists()) {
			console::formatter() << "Cache was found at " << cachePath;
			return getCachePath();
		}
		else {
			console::formatter() << "Cache entry found, but the file dose not exist. Location: "
				<< cachePath;
			return sourcePath;
		}
	}


	inline String sanitize(const String& input)
	{
		String output = input;

		const char* invalid = "<>:\"/\\|?*";

		for (t_size i = 0; i < output.length(); i++)
		{
			if (strchr(invalid, output[i]) != nullptr)
			{
				output.set_char(i, '_');
			}
		}

		return output;
	}

	inline String generateCachePath() {
		
		String path = "";

		path << sanitize(artist);
		path << "/";
		path << sanitize(album);
		path << "/";
		path << formatTitle(sourcePath);

		return path;
	}
	CachedItem();
	CachedItem(
		String _sourcePath,
		String _cachePath,
		String _lastSeen = "",
		String _lastPLayed = "",
		String _status = ""
	){
		sourcePath = _sourcePath;
		cachePath = _cachePath;
		cacheDirectory = getParentPath(cachePath);
		if(_lastSeen.isEmpty()) lastSeen = atoi(_lastSeen.c_str());
		if (_lastPLayed.isEmpty()) lastPlayed = atoi(_lastPLayed.c_str());
		if (_status.isEmpty()) status = static_cast<CacheStatus>(atoi(_status.c_str()));
	}
	CachedItem(metadb_handle_ptr handle) {
		metadb_info_container::ptr infoContainer;
		if (handle->get_info_ref(infoContainer)) {
			parseMetadata(infoContainer);
		}
		extension = getExtension(handle->get_path());
		sourcePath = handle->get_path();
		cachePath = generateCachePath(); 
		cacheDirectory = getParentPath(cachePath);
		lastSeen = getUnixTime();
		lastPlayed = NULL;
	}
	inline int insert() {
		if (CacheDatabase::db == nullptr) return 1;
		const char* sql =
			"INSERT INTO Cache (SourcePath, CachePath, LastSeen, Status) VALUES (?, ?, ?, ?);";
		sqlite3_stmt* stmt;

		if (sqlite3_prepare_v2(CacheDatabase::db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
			console::formatter() << "Prepare failed: "
				<< sqlite3_errmsg(CacheDatabase::db);
			return 1;
		}
		if (sqlite3_bind_text(stmt, 1, sourcePath.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
		{
			sqlite3_finalize(stmt);
			return 1;
		}
		if (sqlite3_bind_text(stmt, 2, cachePath.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK)
		{
			sqlite3_finalize(stmt);
			return 1;
		}
		if (sqlite3_bind_int64(stmt, 3, lastSeen) != SQLITE_OK)
		{
			sqlite3_finalize(stmt);
			return 1;
		}

		if (sqlite3_bind_int(stmt, 4, static_cast<int>(status)) != SQLITE_OK)
		{
			sqlite3_finalize(stmt);
			return 1;
		}
		if (sqlite3_step(stmt) != SQLITE_DONE)
		{
			console::formatter() << "Insert failed: "
				<< sqlite3_errmsg(CacheDatabase::db);
			sqlite3_finalize(stmt);
			return 1;
		}

		sqlite3_finalize(stmt);

		return 0;
	}
	
	inline static Nullable<CachedItem> fromPath(String path) {
		auto row = getExistingItem(path);
		if (row.has_value()) {
			return fromRow(row.value());
		}
		else {
			return std::nullopt;
		}
		
	}

	inline bool cacheExists() {
		// TODO: Replace with propper checks, for now assume all cache exist
		return true;
	}
};
