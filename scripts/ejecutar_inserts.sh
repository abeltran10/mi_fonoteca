{ echo "BEGIN TRANSACTION;"; cat inserts.sql; echo "COMMIT;"; } | sqlite3 fonoteca.db

