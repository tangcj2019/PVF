import re
import json

with open('doc/05-mysql/database/pvfforecast_2026_0209.sql', 'r', encoding='utf-8') as f:
    content = f.read()

tables = {}
pattern = r'CREATE TABLE `(\w+)`\s*\((.*?)\)(?:\s*ENGINE|\s*;)'
matches = re.findall(pattern, content, re.DOTALL | re.IGNORECASE)

for table_name, fields_str in matches:
    fields = []
    field_pattern = r'`(\w+)`\s+\w+'
    field_matches = re.findall(field_pattern, fields_str)
    fields = [f for f in field_matches if f.lower() not in ['primary', 'unique', 'index', 'key', 'constraint']]
    if fields:
        tables[table_name] = fields

output_file = 'my-project-backend/src/main/resources/database-alltables.json'
with open(output_file, 'w', encoding='utf-8') as f:
    json.dump(tables, f, indent=2, ensure_ascii=False)

print(f"提取了 {len(tables)} 张表")
print(f"已保存到: {output_file}")
for t in sorted(tables.keys()):
    print(f"{t}: {len(tables[t])} 字段")
