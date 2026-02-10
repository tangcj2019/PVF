-- ============================================
-- 用户权限管理系统 - 数据库表创建
-- 创建日期：2026-02-09
-- ============================================

-- 删除已存在的表
DROP TABLE IF EXISTS sys_role_permission;
DROP TABLE IF EXISTS sys_user;

-- ============================================
-- 1. 用户表
-- ============================================
CREATE TABLE sys_user (
    id INT PRIMARY KEY AUTO_INCREMENT COMMENT '序号',
    username VARCHAR(50) UNIQUE NOT NULL COMMENT '用户名',
    password VARCHAR(255) NOT NULL COMMENT '密码（加密）',
    real_name VARCHAR(100) COMMENT '姓名',
    company VARCHAR(200) COMMENT '所属公司',
    role VARCHAR(20) NOT NULL DEFAULT 'user' COMMENT '角色：admin/user/guest',
    gender VARCHAR(10) COMMENT '性别：男/女',
    phone VARCHAR(20) COMMENT '手机号',
    email VARCHAR(100) COMMENT '邮箱',
    expire_time DATETIME COMMENT '到期时间',
    status TINYINT DEFAULT 1 COMMENT '状态：1-启用，0-禁用',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
    last_login_time TIMESTAMP NULL COMMENT '最后登录时间',
    INDEX idx_username (username),
    INDEX idx_role (role),
    INDEX idx_status (status)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='系统用户表';

-- ============================================
-- 2. 角色权限表
-- ============================================
CREATE TABLE sys_role_permission (
    id INT PRIMARY KEY AUTO_INCREMENT,
    role VARCHAR(20) NOT NULL COMMENT '角色：admin/user/guest',
    menu_id INT NOT NULL COMMENT '菜单ID',
    permission VARCHAR(100) COMMENT '权限标识',
    can_view TINYINT DEFAULT 1 COMMENT '可查看',
    can_add TINYINT DEFAULT 0 COMMENT '可添加',
    can_edit TINYINT DEFAULT 0 COMMENT '可编辑',
    can_delete TINYINT DEFAULT 0 COMMENT '可删除',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_role (role),
    INDEX idx_menu (menu_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='角色权限表';

-- ============================================
-- 3. 插入初始管理员用户
-- ============================================
-- 注意：密码字段暂时留空，请通过以下方式之一设置密码：
-- 方式1：启动后端后，使用前端"添加用户"功能创建用户（推荐） admin  admin
-- 方式2：使用下面的UPDATE语句手动设置BCrypt加密后的密码

-- 创建初始用户（密码为空，需要后续设置）
INSERT INTO sys_user (username, password, real_name, company, role, gender, phone, email, status) VALUES
('admin', '$2a$10$NS79fg6.kOxR7CmfZuSbFOP2ZqVIn3i9xfrkmNadraRFqSUjseaGK', 'sysadmin', 'sys', 'admin', 'woman', '13800138000', 'admin@example.com', 1);

-- 如果你已经有BCrypt加密的密码hash，可以使用以下格式插入：
-- BCrypt密码示例（这些是示例hash，实际使用时需要替换）：
-- admin123 的BCrypt hash: $2a$10$92IXUNpkjO0rOQ5byMi.Ye4oKoEa3Ro9llC/.og/at2.uheWG/igi
-- user123 的BCrypt hash:  $2a$10$N9qo8uLOickgx2ZMRZoMyeIjZAgcfl7p92ldGxad68LJZdL17lhWy
-- guest123 的BCrypt hash: $2a$10$N9qo8uLOickgx2ZMRZoMyeIjZAgcfl7p92ldGxad68LJZdL17lhWy

-- 暂时不插入初始用户，请通过前端添加用户功能创建
-- 或者使用下面的SQL手动插入（需要先生成正确的BCrypt hash）

-- ============================================
-- 4. 插入角色权限配置
-- ============================================

-- admin角色：所有菜单权限
INSERT INTO sys_role_permission (role, menu_id, permission, can_view, can_add, can_edit, can_delete) VALUES
('admin', 1, 'data:view', 1, 1, 1, 1),
('admin', 2, 'debug:view', 1, 1, 1, 1),
('admin', 3, 'simulation:view', 1, 1, 1, 1),
('admin', 4, 'system:view', 1, 1, 1, 1);

-- user角色：除系统管理外的权限
INSERT INTO sys_role_permission (role, menu_id, permission, can_view, can_add, can_edit, can_delete) VALUES
('user', 1, 'data:view', 1, 0, 0, 0),
('user', 2, 'debug:view', 1, 1, 1, 0);

-- guest角色：只有数据展示权限
INSERT INTO sys_role_permission (role, menu_id, permission, can_view, can_add, can_edit, can_delete) VALUES
('guest', 1, 'data:view', 1, 0, 0, 0);

-- ============================================
-- 5. 查询验证
-- ============================================
SELECT '用户表创建完成' AS status;
SELECT * FROM sys_user;

SELECT '角色权限表创建完成' AS status;
SELECT * FROM sys_role_permission;
