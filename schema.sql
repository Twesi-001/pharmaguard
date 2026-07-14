CREATE DATABASE IF NOT EXISTS pharmaguard;
USE pharmaguard;

CREATE TABLE IF NOT EXISTS readings (
    reading_id INT AUTO_INCREMENT PRIMARY KEY,
    temperature FLOAT NOT NULL,
    humidity FLOAT NOT NULL,
    status VARCHAR(20),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
