#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
对比数据库表结构和Entity类，生成差异报告
"""
import json
from pathlib import Path

def load_json(file_path):
    """加载JSON文件"""
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            return json.load(f)
    except FileNotFoundError:
        print(f"错误：文件不存在 {file_path}")
        return {}
    except json.JSONDecodeError as e:
        print(f"错误：JSON格式错误 {file_path}: {e}")
        return {}

def compare_tables(db_tables, entity_tables):
    """对比数据库表和Entity类"""
    diff_report = {
        "summary": {},
        "missing_in_entity": {
            "tables": [],
            "fields": []
        },
        "missing_in_database": {
            "tables": [],
            "fields": []
        },
        "matched_tables": []
    }
    
    db_table_names = set(db_tables.keys())
    entity_table_names = set(entity_tables.keys())
    
    # 1. Entity类缺少的表（数据库有，Entity没有）
    missing_entity_tables = db_table_names - entity_table_names
    for table in sorted(missing_entity_tables):
        diff_report["missing_in_entity"]["tables"].append({
            "table_name": table,
            "field_count": len(db_tables[table]),
            "fields": db_tables[table]
        })
    
    # 2. 数据库缺少的表（Entity有，数据库没有）
    missing_db_tables = entity_table_names - db_table_names
    for table in sorted(missing_db_tables):
        diff_report["missing_in_database"]["tables"].append({
            "table_name": table,
            "field_count": len(entity_tables[table]),
            "fields": entity_tables[table]
        })
    
    # 3. 对比共同的表的字段差异
    common_tables = db_table_names & entity_table_names
    for table in sorted(common_tables):
        db_fields = set(db_tables[table])
        entity_fields = set(entity_tables[table])
        
        # Entity类缺少的字段
        missing_entity_fields = db_fields - entity_fields
        if missing_entity_fields:
            diff_report["missing_in_entity"]["fields"].append({
                "table_name": table,
                "missing_count": len(missing_entity_fields),
                "missing_fields": sorted(missing_entity_fields),
                "entity_has": len(entity_fields),
                "db_has": len(db_fields)
            })
        
        # 数据库缺少的字段
        missing_db_fields = entity_fields - db_fields
        if missing_db_fields:
            diff_report["missing_in_database"]["fields"].append({
                "table_name": table,
                "missing_count": len(missing_db_fields),
                "missing_fields": sorted(missing_db_fields),
                "entity_has": len(entity_fields),
                "db_has": len(db_fields)
            })
        
        # 完全匹配的表
        if not missing_entity_fields and not missing_db_fields:
            diff_report["matched_tables"].append({
                "table_name": table,
                "field_count": len(db_fields)
            })
    
    # 统计信息
    diff_report["summary"] = {
        "db_table_count": len(db_table_names),
        "entity_table_count": len(entity_table_names),
        "common_table_count": len(common_tables),
        "matched_table_count": len(diff_report["matched_tables"]),
        "entity_missing_table_count": len(diff_report["missing_in_entity"]["tables"]),
        "entity_missing_field_count": len(diff_report["missing_in_entity"]["fields"]),
        "db_missing_table_count": len(diff_report["missing_in_database"]["tables"]),
        "db_missing_field_count": len(diff_report["missing_in_database"]["fields"])
    }
    
    return diff_report

def generate_markdown_report(diff_report, output_file):
    """生成Markdown格式的修改指南"""
    lines = []
    lines.append("# 数据库与Entity类差异报告")
    lines.append("")
    lines.append("## 统计摘要")
    lines.append("")
    summary = diff_report["summary"]
    lines.append(f"- 数据库表数量: {summary['db_table_count']}")
    lines.append(f"- Entity类数量: {summary['entity_table_count']}")
    lines.append(f"- 共同表数量: {summary['common_table_count']}")
    lines.append(f"- 完全匹配: {summary['matched_table_count']}")
    lines.append(f"- Entity类缺少的表: {summary['entity_missing_table_count']}")
    lines.append(f"- Entity类缺少的字段: {summary['entity_missing_field_count']}")
    lines.append(f"- 数据库缺少的表: {summary['db_missing_table_count']}")
    lines.append(f"- 数据库缺少的字段: {summary['db_missing_field_count']}")
    lines.append("")
    
    # Entity类缺少的表
    if diff_report["missing_in_entity"]["tables"]:
        lines.append("## ⚠️ Entity类缺少的表（需要创建Entity类）")
        lines.append("")
        lines.append(f"数据库中有以下 {len(diff_report['missing_in_entity']['tables'])} 张表，但没有对应的Entity类：")
        lines.append("")
        for item in diff_report["missing_in_entity"]["tables"]:
            lines.append(f"### {item['table_name']} ({item['field_count']} 字段)")
            lines.append("")
            lines.append("**字段列表：**")
            lines.append("```")
            lines.append(", ".join(item['fields']))
            lines.append("```")
            lines.append("")
            lines.append("**操作：** 创建对应的Entity类")
            lines.append("")
    
    # Entity类缺少的字段（最重要）
    if diff_report["missing_in_entity"]["fields"]:
        lines.append("## 🔵 Entity类缺少的字段（需要补充字段）⚠️ 重点")
        lines.append("")
        lines.append(f"以下 {len(diff_report['missing_in_entity']['fields'])} 张表的Entity类缺少字段：")
        lines.append("")
        for item in diff_report["missing_in_entity"]["fields"]:
            lines.append(f"### {item['table_name']}")
            lines.append("")
            lines.append(f"- Entity类有: {item['entity_has']} 字段")
            lines.append(f"- 数据库有: {item['db_has']} 字段")
            lines.append(f"- 缺少: {item['missing_count']} 字段")
            lines.append("")
            lines.append("**需要添加的字段：**")
            lines.append("```")
            lines.append(", ".join(item['missing_fields']))
            lines.append("```")
            lines.append("")
            lines.append("**操作步骤：**")
            lines.append(f"1. 打开 `my-project-backend/src/main/java/com/myproject/entity/{table_to_class(item['table_name'])}.java`")
            lines.append("2. 添加缺少的字段（参考字段类型对应表）")
            lines.append("3. 添加getter/setter方法")
            lines.append("")
    
    # 数据库缺少的表
    if diff_report["missing_in_database"]["tables"]:
        lines.append("## 数据库缺少的表（可通过页面批量创建）")
        lines.append("")
        lines.append(f"Entity类中有以下 {len(diff_report['missing_in_database']['tables'])} 张表，但数据库中不存在：")
        lines.append("")
        for item in diff_report["missing_in_database"]["tables"]:
            lines.append(f"- {item['table_name']} ({item['field_count']} 字段)")
        lines.append("")
    
    # 数据库缺少的字段
    if diff_report["missing_in_database"]["fields"]:
        lines.append("## 数据库缺少的字段（可通过页面批量添加）")
        lines.append("")
        lines.append(f"以下 {len(diff_report['missing_in_database']['fields'])} 张表在数据库中缺少字段：")
        lines.append("")
        for item in diff_report["missing_in_database"]["fields"]:
            lines.append(f"### {item['table_name']}")
            lines.append(f"- 缺少字段: {', '.join(item['missing_fields'])}")
            lines.append("")
    
    # 完全匹配的表
    if diff_report["matched_tables"]:
        lines.append("## ✅ 完全匹配的表")
        lines.append("")
        lines.append(f"以下 {len(diff_report['matched_tables'])} 张表完全匹配：")
        lines.append("")
        for item in diff_report["matched_tables"]:
            lines.append(f"- {item['table_name']} ({item['field_count']} 字段)")
        lines.append("")
    
    # 字段类型对应表
    lines.append("## 附录：字段类型对应表")
    lines.append("")
    lines.append("| 数据库类型 | Java类型 | 示例 |")
    lines.append("|-----------|---------|------|")
    lines.append("| INT, BIGINT | Long | private Long id; |")
    lines.append("| TINYINT | Integer | private Integer status; |")
    lines.append("| VARCHAR, TEXT | String | private String name; |")
    lines.append("| DATETIME, TIMESTAMP | LocalDateTime | private LocalDateTime curtime; |")
    lines.append("| DATE | LocalDate | private LocalDate sourceDate; |")
    lines.append("| DECIMAL | BigDecimal | private BigDecimal totalP; |")
    lines.append("")
    
    # 写入文件
    with open(output_file, 'w', encoding='utf-8') as f:
        f.write('\n'.join(lines))

def table_to_class(table_name):
    """将表名转换为类名"""
    # 去掉下划线，首字母大写
    parts = table_name.split('_')
    return ''.join(word.capitalize() for word in parts)

def main():
    print("=" * 60)
    print("开始对比数据库表和Entity类...")
    print("=" * 60)
    
    # 1. 加载数据
    db_file = Path('my-project-backend/src/main/resources/database-alltables.json')
    entity_file = Path('my-project-backend/src/main/resources/entity-tables.json')
    
    db_tables = load_json(db_file)
    entity_tables = load_json(entity_file)
    
    if not db_tables:
        print("错误：无法加载数据库表结构")
        return
    
    if not entity_tables:
        print("错误：无法加载Entity表结构，请先运行 scan_entity_tables.py")
        return
    
    # 3. 对比
    print(f"\n数据库表: {len(db_tables)}")
    print(f"Entity类: {len(entity_tables)}")
    
    diff_report = compare_tables(db_tables, entity_tables)
    
    # 4. 保存JSON报告
    json_output = 'my-project-backend/src/main/resources/tables-diff-report.json'
    with open(json_output, 'w', encoding='utf-8') as f:
        json.dump(diff_report, f, indent=2, ensure_ascii=False)
    print(f"\n✓ 差异报告已保存到: {json_output}")
    
    # 5. 生成Markdown报告
    md_output = 'doc/02-实现方案/02_10/Entity修改指南_自动生成.md'
    generate_markdown_report(diff_report, md_output)
    print(f"✓ 修改指南已保存到: {md_output}")
    
    # 6. 显示摘要
    print("\n" + "=" * 60)
    print("对比完成！")
    print("=" * 60)
    summary = diff_report["summary"]
    print(f"\n统计摘要：")
    print(f"  完全匹配: {summary['matched_table_count']} 张表")
    print(f"  Entity类缺少: {summary['entity_missing_table_count']} 张表, {summary['entity_missing_field_count']} 组字段")
    print(f"  数据库缺少: {summary['db_missing_table_count']} 张表, {summary['db_missing_field_count']} 组字段")
    
    if summary['entity_missing_table_count'] > 0 or summary['entity_missing_field_count'] > 0:
        print(f"\n⚠️ 需要修改Java代码！")
        print(f"   请查看修改指南: {md_output}")

if __name__ == '__main__':
    try:
        main()
        import sys
        sys.exit(0)  # 明确返回0表示成功
    except Exception as e:
        print(f"错误: {e}")
        import sys
        sys.exit(1)  # 返回1表示失败
