#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
扫描Entity类，提取表名和字段信息
"""
import os
import re
import json
from pathlib import Path

def extract_table_name(content):
    """从Entity类中提取表名"""
    # 查找 @TableName("table_name")
    match = re.search(r'@TableName\s*\(\s*["\']([^"\']+)["\']\s*\)', content)
    if match:
        return match.group(1)
    
    # 查找 @Table(name = "table_name")
    match = re.search(r'@Table\s*\(\s*name\s*=\s*["\']([^"\']+)["\']\s*\)', content)
    if match:
        return match.group(1)
    
    return None

def extract_fields(content):
    """从Entity类中提取字段名"""
    fields = []
    
    # 查找所有 @TableField("field_name") 或 @Column(name = "field_name")
    # 匹配 @TableField("field_name")
    for match in re.finditer(r'@TableField\s*\(\s*["\']([^"\']+)["\']\s*\)', content):
        field_name = match.group(1)
        if field_name not in fields:
            fields.append(field_name)
    
    # 匹配 @Column(name = "field_name")
    for match in re.finditer(r'@Column\s*\(\s*name\s*=\s*["\']([^"\']+)["\']\s*\)', content):
        field_name = match.group(1)
        if field_name not in fields:
            fields.append(field_name)
    
    # 查找没有注解的字段（private 类型 字段名;）
    # 这些字段名需要转换为snake_case
    for match in re.finditer(r'private\s+\w+(?:<[^>]+>)?\s+(\w+)\s*;', content):
        java_field = match.group(1)
        # 跳过常见的非数据库字段
        if java_field in ['serialVersionUID']:
            continue
        # 转换为snake_case
        snake_field = camel_to_snake(java_field)
        if snake_field not in fields:
            fields.append(snake_field)
    
    return fields

def camel_to_snake(name):
    """将驼峰命名转换为下划线命名"""
    # 在大写字母前插入下划线
    s1 = re.sub('(.)([A-Z][a-z]+)', r'\1_\2', name)
    # 处理连续大写字母
    return re.sub('([a-z0-9])([A-Z])', r'\1_\2', s1).lower()

def scan_entity_directory(entity_dir):
    """扫描Entity目录，提取所有表和字段信息"""
    entity_tables = {}
    
    entity_path = Path(entity_dir)
    if not entity_path.exists():
        print(f"错误：目录不存在 {entity_dir}")
        return entity_tables
    
    java_files = list(entity_path.glob('*.java'))
    print(f"找到 {len(java_files)} 个Entity类文件")
    
    for java_file in java_files:
        try:
            with open(java_file, 'r', encoding='utf-8') as f:
                content = f.read()
            
            # 提取表名
            table_name = extract_table_name(content)
            if not table_name:
                # 如果没有@TableName注解，跳过（可能不是Entity类）
                print(f"  跳过 {java_file.name}（没有@TableName注解）")
                continue
            
            # 提取字段
            fields = extract_fields(content)
            
            if fields:
                entity_tables[table_name] = fields
                print(f"  ✓ {java_file.name} -> {table_name} ({len(fields)} 字段)")
            else:
                print(f"  ⚠ {java_file.name} -> {table_name} (0 字段)")
        
        except Exception as e:
            print(f"  ✗ 处理 {java_file.name} 时出错: {e}")
    
    return entity_tables

def main():
    # Entity类目录
    entity_dir = 'my-project-backend/src/main/java/com/myproject/entity'
    
    print("=" * 60)
    print("开始扫描Entity类...")
    print("=" * 60)
    
    # 扫描Entity类
    entity_tables = scan_entity_directory(entity_dir)
    
    # 排序
    entity_tables = dict(sorted(entity_tables.items()))
    
    # 保存到entity-tables.json
    output_file = 'my-project-backend/src/main/resources/entity-tables.json'
    with open(output_file, 'w', encoding='utf-8') as f:
        json.dump(entity_tables, f, indent=2, ensure_ascii=False)
    
    print("\n" + "=" * 60)
    print(f"扫描完成！")
    print(f"总共扫描到 {len(entity_tables)} 张表")
    print(f"结果已保存到: {output_file}")
    print("=" * 60)
    
    # 显示统计
    total_fields = sum(len(fields) for fields in entity_tables.values())
    print(f"\n统计信息：")
    print(f"  表数量: {len(entity_tables)}")
    print(f"  字段总数: {total_fields}")
    print(f"  平均字段数: {total_fields / len(entity_tables):.1f}")

if __name__ == '__main__':
    try:
        main()
        import sys
        sys.exit(0)  # 明确返回0表示成功
    except Exception as e:
        print(f"错误: {e}")
        import sys
        sys.exit(1)  # 返回1表示失败
