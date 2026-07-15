-- ============================================================
-- IntelligentSystem 数据库初始化脚本
-- 执行前请确保 MySQL 服务已启动
-- 执行命令: mysql -u root -p < setup_database.sql
-- ============================================================

CREATE DATABASE IF NOT EXISTS IntelligentSystem
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;

USE IntelligentSystem;

-- 甲方账户表
CREATE TABLE IF NOT EXISTS party_a (
    id       INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50)  UNIQUE NOT NULL,
    password VARCHAR(255) NOT NULL,
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 乙方账户表
CREATE TABLE IF NOT EXISTS party_b (
    id       INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50)  UNIQUE NOT NULL,
    password VARCHAR(255) NOT NULL,
    created_at DATETIME DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 乙方提交的报表表
CREATE TABLE IF NOT EXISTS reports (
    id             INT AUTO_INCREMENT PRIMARY KEY,
    file_name      VARCHAR(255) NOT NULL,
    approver       VARCHAR(100),
    reviewer       VARCHAR(100),
    checker        VARCHAR(100),
    author         VARCHAR(100),
    sec1_content   TEXT,
    sec2_content   TEXT,
    sec3_content   TEXT,
    sec4_content   TEXT,
    sec5_content   TEXT,
    sec6_content   TEXT,
    sec5_image     LONGBLOB,
    sec6_image     LONGBLOB,
    status         ENUM('pending','approved','rejected') DEFAULT 'pending',
    review_comment TEXT,
    submitted_by   VARCHAR(50),
    submitted_at   DATETIME DEFAULT CURRENT_TIMESTAMP,
    reviewed_at    DATETIME,
    reviewed_by    VARCHAR(50)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- 默认账户（密码均为 123456，生产环境请修改）
INSERT IGNORE INTO party_a (username, password) VALUES ('admin',     '123456');
INSERT IGNORE INTO party_b (username, password) VALUES ('company_b', '123456');

SELECT '数据库初始化完成！' AS 状态;
