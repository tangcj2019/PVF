<template>
  <div class="db-manage">
    <el-card>
      <el-tabs v-model="activeTab">
        <el-tab-pane label="新建表" name="create">
          <el-upload drag :auto-upload="false" :on-change="handleFileChange" accept=".sql">
            <el-icon class="el-icon--upload"><upload-filled /></el-icon>
            <div>点击或拖拽SQL文件到此处</div>
          </el-upload>
          <el-button @click="executeSql" type="primary" :loading="loading" style="margin-top:20px">执行SQL</el-button>
          <el-card v-if="logs.length" style="margin-top:20px">
            <div v-for="(log,i) in logs" :key="i" :style="{color:log.startsWith('✓')?'green':'red'}">{{log}}</div>
          </el-card>
        </el-tab-pane>
        
        <el-tab-pane label="版本更新" name="update">
          <!-- 功能说明 -->
          <el-card style="margin-bottom:20px;background:#1e3a5f">
            <h3 style="margin:0 0 15px 0;color:#1976d2">📋 双向对比逻辑说明</h3>
            <el-row :gutter="20">
              <el-col :span="12">
                <div style="padding:15px;background:#0a1929;border:2px solid #e6a23c;border-radius:4px">
                  <h4 style="margin:0 0 10px 0;color:#e6a23c">🔄 逻辑1：配置文件 → 数据库</h4>
                  <p style="margin:5px 0;font-size:13px;color:#909399">对比方向：entity-tables.json（标准） → MySQL数据库（实际）</p>
                  <p style="margin:5px 0;font-size:13px;color:#fff">目的：确保数据库符合程序定义</p>
                  <p style="margin:5px 0;font-size:13px;color:#67c23a">✓ 可以通过页面批量操作（创建表/添加字段）</p>
                  <div style="margin-top:10px;padding:10px;background:#1e3a5f;border-radius:4px">
                    <div style="font-size:12px;color:#e6a23c">检测结果：</div>
                    <div style="font-size:12px;color:#fff;margin-top:5px">• 数据库缺少的表 → 需要在数据库中创建</div>
                    <div style="font-size:12px;color:#fff">• 数据库缺少的字段 → 需要在数据库表中添加</div>
                  </div>
                </div>
              </el-col>
              <el-col :span="12">
                <div style="padding:15px;background:#0a1929;border:2px solid #409eff;border-radius:4px">
                  <h4 style="margin:0 0 10px 0;color:#409eff">🔄 逻辑2：数据库 → 配置文件（Entity类）</h4>
                  <p style="margin:5px 0;font-size:13px;color:#909399">对比方向：MySQL数据库（实际） → entity-tables.json（标准）</p>
                  <p style="margin:5px 0;font-size:13px;color:#fff">目的：确保程序符合数据库定义</p>
                  <p style="margin:5px 0;font-size:13px;color:#f56c6c">✗ 需要手动修改Java代码（Entity类）</p>
                  <div style="margin-top:10px;padding:10px;background:#1e3a5f;border-radius:4px">
                    <div style="font-size:12px;color:#409eff">检测结果：</div>
                    <div style="font-size:12px;color:#fff;margin-top:5px">• Entity类缺少的表 → 需要创建Entity类</div>
                    <div style="font-size:12px;color:#fff">• Entity类缺少的字段 → 需要在Entity类中添加</div>
                  </div>
                </div>
              </el-col>
            </el-row>
          </el-card>

          <!-- 检查按钮 -->
          <el-row :gutter="20" style="margin-bottom:20px">
            <el-col :span="12">
              <el-button @click="compareStructure" type="warning" :loading="loading" size="large" style="width:100%">
                <span style="font-size:16px">🔄 逻辑1：检查差异（配置→数据库）</span>
              </el-button>
            </el-col>
            <el-col :span="12">
              <el-button @click="showLogic2Steps" type="primary" :loading="loading" size="large" style="width:100%">
                <span style="font-size:16px">🔄 逻辑2：版本更新流程（数据库→Entity）</span>
              </el-button>
            </el-col>
          </el-row>
          
          <!-- 逻辑2步骤展示 -->
          <el-card v-if="showLogic2" style="margin-top:20px;border:2px solid #409eff">
            <h3 style="margin:0 0 15px 0;color:#409eff">🔄 逻辑2：版本更新流程（5个步骤）</h3>
            
            <!-- 步骤0：环境检查 -->
            <el-card style="margin-bottom:15px;background:#1e3a5f;border:2px solid #67c23a">
              <div style="display:flex;justify-content:space-between;align-items:center">
                <div style="flex:1">
                  <h4 style="margin:0;color:#67c23a">步骤0：环境检查（必须先执行）</h4>
                  <p style="margin:5px 0 0 0;font-size:13px;color:#909399">检查Python环境和必需文件是否就绪</p>
                </div>
                <div>
                  <el-button @click="checkEnvironment" type="success" size="small" :loading="step0Loading">检查环境</el-button>
                  <el-button @click="step0DetailVisible=!step0DetailVisible" size="small" link>{{step0DetailVisible?'隐藏':'查看'}}详情</el-button>
                </div>
              </div>
              <el-collapse-transition>
                <div v-show="step0DetailVisible" style="margin-top:15px;padding-top:15px;border-top:1px solid #0a1929">
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>检查项：</strong></p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">1. Python是否已安装（python --version）</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">2. 项目根目录是否正确（D:\PVF_WEB）</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">3. Python脚本是否存在（extract_tables.py, scan_entity_tables.py, compare_tables.py）</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">4. SQL文件是否存在（doc/05-mysql/database/pvfforecast_2026_0209.sql）</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">5. Entity目录是否存在（my-project-backend/src/main/java/com/myproject/entity）</p>
                </div>
              </el-collapse-transition>
              <div v-if="step0Result" style="margin-top:15px;padding:10px;background:#0a1929;border-radius:4px">
                <div v-for="(item,i) in step0Result.checks" :key="i" :style="{color:item.pass?'#67c23a':'#f56c6c',fontSize:'13px',margin:'3px 0'}">
                  {{item.pass?'✓':'✗'}} {{item.name}}: {{item.message}}
                </div>
                <div v-if="step0Result.allPass" style="color:#67c23a;font-weight:bold;margin-top:10px">✓ 环境检查通过，可以继续执行后续步骤</div>
                <div v-else style="color:#f56c6c;font-weight:bold;margin-top:10px">✗ 环境检查未通过，请先解决上述问题</div>
              </div>
            </el-card>
            
            <!-- 步骤1：提取数据库表结构 -->
            <el-card style="margin-bottom:15px;background:#1e3a5f">
              <div style="display:flex;justify-content:space-between;align-items:center">
                <div style="flex:1">
                  <h4 style="margin:0;color:#409eff">步骤1：提取数据库表结构</h4>
                  <p style="margin:5px 0 0 0;font-size:13px;color:#909399">从MySQL数据库读取所有表和字段，保存到database-alltables.json</p>
                </div>
                <div>
                  <el-button @click="executeStep1" type="primary" size="small" :loading="step1Loading">执行步骤1</el-button>
                  <el-button @click="exportStep1Result" size="small" :disabled="!step1Result" icon="Download">导出JSON</el-button>
                  <el-button @click="step1DetailVisible=!step1DetailVisible" size="small" link>{{step1DetailVisible?'隐藏':'查看'}}详情</el-button>
                </div>
              </div>
              <el-collapse-transition>
                <div v-show="step1DetailVisible" style="margin-top:15px;padding-top:15px;border-top:1px solid #0a1929">
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>说明：</strong>此步骤从数据库INFORMATION_SCHEMA中提取所有表的结构信息</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>输出文件：</strong>my-project-backend/src/main/resources/database-alltables.json</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>用途：</strong>作为数据库实际结构的快照，用于后续对比</p>
                </div>
              </el-collapse-transition>
              <div v-if="step1Result" style="margin-top:15px;padding:10px;background:#0a1929;border-radius:4px">
                <div style="color:#67c23a">✓ {{step1Result.message}}</div>
                <div style="color:#909399;font-size:12px;margin-top:5px">表数量：{{step1Result.tableCount}}</div>
              </div>
            </el-card>
            
            <!-- 步骤2：扫描Entity类 -->
            <el-card style="margin-bottom:15px;background:#1e3a5f">
              <div style="display:flex;justify-content:space-between;align-items:center">
                <div style="flex:1">
                  <h4 style="margin:0;color:#409eff">步骤2：扫描Entity类</h4>
                  <p style="margin:5px 0 0 0;font-size:13px;color:#909399">扫描所有Entity类，提取@TableName注解的表名和字段，保存到entity-tables.json</p>
                </div>
                <div>
                  <el-button @click="()=>showExecutionDialog('step2')" type="warning" size="small">执行模式</el-button>
                  <el-button @click="executeStep2Auto" type="primary" size="small" :loading="step2Loading">自动执行</el-button>
                  <el-button @click="readStep2Result" size="small" :loading="step2Loading">读取结果</el-button>
                  <el-button @click="exportStep2Result" size="small" :disabled="!step2Result" icon="Download">导出JSON</el-button>
                  <el-button @click="step2DetailVisible=!step2DetailVisible" size="small" link>{{step2DetailVisible?'隐藏':'查看'}}详情</el-button>
                </div>
              </div>
              <el-collapse-transition>
                <div v-show="step2DetailVisible" style="margin-top:15px;padding-top:15px;border-top:1px solid #0a1929">
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>说明：</strong>扫描Entity目录下所有.java文件，提取@TableName注解和字段信息</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>脚本文件：</strong>scan_entity_tables.py</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>输出文件：</strong>my-project-backend/src/main/resources/entity-tables.json</p>
                </div>
              </el-collapse-transition>
              <div v-if="step2Result" style="margin-top:15px;padding:10px;background:#0a1929;border-radius:4px">
                <div style="color:#67c23a">✓ {{step2Result.message}}</div>
                <div style="color:#909399;font-size:12px;margin-top:5px">Entity类数量：{{step2Result.tableCount}}</div>
              </div>
            </el-card>
            
            <!-- 步骤3：对比差异 -->
            <el-card style="margin-bottom:15px;background:#1e3a5f">
              <div style="display:flex;justify-content:space-between;align-items:center">
                <div style="flex:1">
                  <h4 style="margin:0;color:#409eff">步骤3：对比差异</h4>
                  <p style="margin:5px 0 0 0;font-size:13px;color:#909399">对比database-alltables.json和entity-tables.json，生成差异报告</p>
                </div>
                <div>
                  <el-button @click="()=>showExecutionDialog('step3')" type="warning" size="small">执行模式</el-button>
                  <el-button @click="executeStep3Auto" type="primary" size="small" :loading="step3Loading">自动执行</el-button>
                  <el-button @click="readStep3Result" size="small" :loading="step3Loading">读取结果</el-button>
                  <el-button @click="exportStep3Result" size="small" :disabled="!step3Result" icon="Download">导出JSON</el-button>
                  <el-button @click="step3DetailVisible=!step3DetailVisible" size="small" link>{{step3DetailVisible?'隐藏':'查看'}}详情</el-button>
                </div>
              </div>
              <el-collapse-transition>
                <div v-show="step3DetailVisible" style="margin-top:15px;padding-top:15px;border-top:1px solid #0a1929">
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>说明：</strong>对比两个JSON文件，生成差异报告和修改指南</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>脚本文件：</strong>compare_tables.py</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>输出文件：</strong>tables-diff-report.json, Entity修改指南_自动生成.md</p>
                </div>
              </el-collapse-transition>
              <div v-if="step3Result" style="margin-top:15px;padding:10px;background:#0a1929;border-radius:4px">
                <div style="color:#67c23a">✓ 对比完成</div>
                <div style="color:#909399;font-size:12px;margin-top:5px">
                  Entity类缺少：{{step3Result.data.summary.entity_missing_table_count}} 张表，{{step3Result.data.summary.entity_missing_field_count}} 组字段
                </div>
                <el-button @click="showStep3DetailDialog" type="primary" size="small" style="margin-top:10px">查看详细差异报告</el-button>
              </div>
            </el-card>
            
            <!-- 步骤4：再次检测 -->
            <el-card style="margin-bottom:15px;background:#1e3a5f">
              <div style="display:flex;justify-content:space-between;align-items:center">
                <div style="flex:1">
                  <h4 style="margin:0;color:#409eff">步骤4：再次检测（验证修改）</h4>
                  <p style="margin:5px 0 0 0;font-size:13px;color:#909399">修改Entity类后，重新执行步骤2和步骤3，验证是否已修复所有差异</p>
                </div>
                <div>
                  <el-button @click="executeStep4" type="success" size="small" :loading="step4Loading">执行验证</el-button>
                  <el-button @click="step4DetailVisible=!step4DetailVisible" size="small" link>{{step4DetailVisible?'隐藏':'查看'}}详情</el-button>
                </div>
              </div>
              <el-collapse-transition>
                <div v-show="step4DetailVisible" style="margin-top:15px;padding-top:15px;border-top:1px solid #0a1929">
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>说明：</strong>在手动修改Entity类后，运行此步骤验证修改是否正确</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0"><strong>操作流程：</strong></p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">1. 根据步骤3生成的修改指南，手动修改Entity类</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">2. 重新运行 python scan_entity_tables.py</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">3. 重新运行 python compare_tables.py</p>
                  <p style="font-size:13px;color:#fff;margin:5px 0 5px 20px">4. 点击"执行验证"查看最新的对比结果</p>
                </div>
              </el-collapse-transition>
              <div v-if="step4Result" style="margin-top:15px;padding:10px;background:#0a1929;border-radius:4px">
                <div :style="{color:step4Result.totalDiff===0?'#67c23a':'#f56c6c'}">
                  {{step4Result.totalDiff===0?'✓ 验证通过！数据库与Entity类完全一致':'⚠ 仍有差异，请继续修改'}}
                </div>
                <div v-if="step4Result.totalDiff>0" style="color:#909399;font-size:12px;margin-top:5px">
                  剩余差异：{{step4Result.totalDiff}} 项
                </div>
              </div>
            </el-card>
          </el-card>
          
          <div v-if="compareResult" style="margin-top:20px">
            <!-- 统计信息 -->
            <el-card>
              <el-row :gutter="20">
                <el-col :span="8">
                  <div style="text-align:center">
                    <div style="font-size:32px;color:#1976d2;font-weight:bold">{{compareResult.dbTableCount}}</div>
                    <div style="color:#909399;margin-top:5px">数据库表数量</div>
                  </div>
                </el-col>
                <el-col :span="8">
                  <div style="text-align:center">
                    <div style="font-size:32px;color:#67c23a;font-weight:bold">{{compareResult.configTableCount}}</div>
                    <div style="color:#909399;margin-top:5px">配置表数量</div>
                  </div>
                </el-col>
                <el-col :span="8">
                  <div style="text-align:center">
                    <div style="font-size:32px;font-weight:bold" :style="{color:totalDiffCount>0?'#f56c6c':'#67c23a'}">{{totalDiffCount}}</div>
                    <div style="color:#909399;margin-top:5px">差异总数</div>
                  </div>
                </el-col>
              </el-row>
            </el-card>
            
            <!-- 逻辑1结果：配置→数据库 -->
            <el-card style="margin-top:20px;border:2px solid #e6a23c" v-if="compareResult.missingTablesInDb.length || compareResult.missingFieldsInDb.length">
              <h3 style="margin:0 0 15px 0;color:#e6a23c">📊 逻辑1结果：配置文件 → 数据库</h3>
              <el-alert type="warning" :closable="false" style="margin-bottom:15px">
                <template #title>
                  <span style="font-size:14px">以下是配置文件中有但数据库中缺少的内容，可以通过页面批量操作修复</span>
                </template>
              </el-alert>
              
              <!-- 数据库缺少的表 -->
              <div v-if="compareResult.missingTablesInDb.length" style="margin-bottom:20px">
                <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:15px">
                  <h4 style="color:#f56c6c;margin:0">🔴 数据库缺少的表 ({{compareResult.missingTablesInDb.length}})</h4>
                  <div>
                    <el-button @click="selectAllMissingTables" size="small">全选</el-button>
                    <el-button @click="createSelectedTables" type="primary" size="small" :disabled="!selectedMissingTables.length">批量创建 ({{selectedMissingTables.length}})</el-button>
                  </div>
                </div>
                <el-table :data="compareResult.missingTablesInDb" @selection-change="handleMissingTableSelection" max-height="300">
                  <el-table-column type="selection" width="55"/>
                  <el-table-column prop="seq" label="序号" width="80"/>
                  <el-table-column prop="tableName" label="表名" width="300"/>
                  <el-table-column prop="fieldCount" label="字段数" width="100"/>
                  <el-table-column prop="fields" label="字段列表" show-overflow-tooltip/>
                </el-table>
              </div>
              
              <!-- 数据库缺少的字段 -->
              <div v-if="compareResult.missingFieldsInDb.length">
                <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:15px">
                  <h4 style="color:#e6a23c;margin:0">🟡 数据库缺少的字段 ({{compareResult.missingFieldsInDb.length}})</h4>
                  <div>
                    <el-button @click="selectAllMissingFields" size="small">全选</el-button>
                    <el-button @click="addSelectedFields" type="warning" size="small" :disabled="!selectedMissingFields.length">批量添加字段 ({{selectedMissingFields.length}})</el-button>
                  </div>
                </div>
                <el-table :data="compareResult.missingFieldsInDb" @selection-change="handleMissingFieldSelection" max-height="300">
                  <el-table-column type="selection" width="55"/>
                  <el-table-column prop="seq" label="序号" width="80"/>
                  <el-table-column prop="tableName" label="表名" width="300"/>
                  <el-table-column prop="missingCount" label="缺少字段数" width="120"/>
                  <el-table-column prop="missingFieldsStr" label="缺少的字段" show-overflow-tooltip/>
                </el-table>
              </div>
            </el-card>
            
            <!-- 逻辑2结果：数据库→配置 -->
            <el-card style="margin-top:20px;border:2px solid #409eff" v-if="compareResult.extraTablesInDb.length || compareResult.extraFieldsInDb.length">
              <h3 style="margin:0 0 15px 0;color:#409eff">📊 逻辑2结果：数据库 → 配置文件（Entity类）</h3>
              <el-alert type="info" :closable="false" style="margin-bottom:15px">
                <template #title>
                  <span style="font-size:14px">以下是数据库中有但Entity类中缺少的内容，需要手动修改Java代码</span>
                </template>
              </el-alert>
              
              <!-- Entity类缺少的表 -->
              <div v-if="compareResult.extraTablesInDb.length" style="margin-bottom:20px">
                <h4 style="color:#67c23a;margin:0 0 10px 0">🟢 Entity类缺少的表 ({{compareResult.extraTablesInDb.length}})</h4>
                <el-alert type="success" :closable="false" style="margin-bottom:10px">
                  <template #title>
                    <span style="font-size:13px">需要操作：为这些表创建对应的Entity类（.java文件）</span>
                  </template>
                </el-alert>
                <el-table :data="compareResult.extraTablesInDb" max-height="300">
                  <el-table-column prop="seq" label="序号" width="80"/>
                  <el-table-column prop="tableName" label="表名" width="300">
                    <template #default="scope">
                      <span style="color:#67c23a;font-weight:bold">{{scope.row.tableName}}</span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="fieldCount" label="字段数" width="100"/>
                  <el-table-column prop="fields" label="字段列表" show-overflow-tooltip/>
                  <el-table-column label="操作建议" width="200">
                    <template #default="scope">
                      <span style="font-size:12px;color:#909399">创建 {{scope.row.tableName | toCamelCase}}.java</span>
                    </template>
                  </el-table-column>
                </el-table>
              </div>
              
              <!-- Entity类缺少的字段（最重要） -->
              <div v-if="compareResult.extraFieldsInDb.length">
                <h4 style="color:#409eff;margin:0 0 10px 0">🔵 Entity类缺少的字段 ({{compareResult.extraFieldsInDb.length}}) ⚠️ 重点关注</h4>
                <el-alert type="info" :closable="false" style="margin-bottom:10px">
                  <template #title>
                    <span style="font-size:13px">需要操作：在对应的Entity类中添加这些字段，并更新entity-tables.json</span>
                  </template>
                </el-alert>
                <el-table :data="compareResult.extraFieldsInDb" max-height="300">
                  <el-table-column prop="seq" label="序号" width="80"/>
                  <el-table-column prop="tableName" label="表名（Entity类名）" width="300">
                    <template #default="scope">
                      <span style="color:#409eff;font-weight:bold">{{scope.row.tableName}}</span>
                    </template>
                  </el-table-column>
                  <el-table-column prop="extraCount" label="缺少字段数" width="120">
                    <template #default="scope">
                      <el-tag type="danger" size="small">{{scope.row.extraCount}}</el-tag>
                    </template>
                  </el-table-column>
                  <el-table-column prop="extraFieldsStr" label="需要添加的字段" show-overflow-tooltip>
                    <template #default="scope">
                      <span style="color:#409eff">{{scope.row.extraFieldsStr}}</span>
                    </template>
                  </el-table-column>
                  <el-table-column label="操作建议" width="150">
                    <template #default="scope">
                      <span style="font-size:12px;color:#909399">修改Entity类</span>
                    </template>
                  </el-table-column>
                </el-table>
              </div>
            </el-card>
            
            <!-- 操作日志 -->
            <el-card v-if="operationLogs.length" style="margin-top:20px">
              <h4 style="margin:0 0 10px 0">📝 操作日志</h4>
              <div v-for="(log,i) in operationLogs" :key="i" :style="{color:log.startsWith('✓')?'#67c23a':'#f56c6c',fontSize:'13px',padding:'3px 0'}">{{log}}</div>
            </el-card>
            
            <!-- 无差异提示 -->
            <el-card v-if="!compareResult.missingTablesInDb.length && !compareResult.missingFieldsInDb.length && !compareResult.extraTablesInDb.length && !compareResult.extraFieldsInDb.length" style="margin-top:20px">
              <div style="text-align:center;padding:20px">
                <div style="font-size:48px;margin-bottom:10px">✅</div>
                <h3 style="color:#67c23a;margin:0">数据库与Entity类完全一致</h3>
                <p style="color:#909399;margin-top:10px">无需进行任何更新操作</p>
              </div>
            </el-card>
          </div>
        </el-tab-pane>
        
        <el-tab-pane label="表备份" name="backup">
          <el-form inline>
            <el-form-item label="表名">
              <el-select v-model="backupTable" placeholder="选择表">
                <el-option v-for="t in tables" :key="t.TABLE_NAME" :label="t.TABLE_NAME" :value="t.TABLE_NAME"/>
              </el-select>
            </el-form-item>
            <el-form-item label="年份">
              <el-input v-model="backupYear" placeholder="2025"/>
            </el-form-item>
            <el-button @click="backupTableAction" type="warning" :loading="loading">备份表</el-button>
          </el-form>
          <el-button @click="loadTables" type="primary" style="margin-top:10px">刷新表列表</el-button>
          <el-table :data="tables" style="margin-top:20px" v-if="tables.length">
            <el-table-column prop="TABLE_NAME" label="表名"/>
            <el-table-column prop="TABLE_ROWS" label="行数"/>
            <el-table-column prop="CREATE_TIME" label="创建时间"/>
          </el-table>
        </el-tab-pane>
      </el-tabs>
    </el-card>
    
    <!-- 执行模式对话框 -->
    <el-dialog v-model="executionDialogVisible" :title="executionDialogTitle" width="700px">
      <div style="padding:10px">
        <h4 style="margin:0 0 15px 0;color:#409eff">功能描述</h4>
        <p style="margin:5px 0;font-size:14px;color:#fff">{{executionDialogDesc}}</p>
        
        <el-divider/>
        
        <h4 style="margin:15px 0;color:#67c23a">模式1：自动运行（推荐）</h4>
        <p style="margin:5px 0;font-size:13px;color:#909399">后端自动调用Python脚本执行，无需手动操作</p>
        <div style="background:#1e3a5f;padding:15px;border-radius:4px;margin-top:10px">
          <p style="margin:5px 0;font-size:13px;color:#fff"><strong>执行流程：</strong></p>
          <p style="margin:5px 0 5px 20px;font-size:13px;color:#fff">1. 后端检查Python环境和脚本文件</p>
          <p style="margin:5px 0 5px 20px;font-size:13px;color:#fff">2. 在项目根目录（D:\PVF_WEB）执行Python脚本</p>
          <p style="margin:5px 0 5px 20px;font-size:13px;color:#fff">3. 自动读取执行结果并显示</p>
          <p style="margin:10px 0 5px 0;font-size:13px;color:#67c23a"><strong>优点：</strong>一键完成，操作简单</p>
          <p style="margin:5px 0;font-size:13px;color:#f56c6c"><strong>注意：</strong>如果执行失败，请使用手动模式</p>
        </div>
        <el-button @click="executeAuto" type="primary" style="margin-top:10px;width:100%" size="large">
          使用自动模式执行
        </el-button>
        
        <el-divider/>
        
        <h4 style="margin:15px 0;color:#e6a23c">模式2：手动运行</h4>
        <p style="margin:5px 0;font-size:13px;color:#909399">适用于自动模式失败或需要自定义操作的情况</p>
        <div style="background:#1e3a5f;padding:15px;border-radius:4px;margin-top:10px">
          <p style="margin:5px 0;font-size:13px;color:#fff"><strong>手动执行步骤：</strong></p>
          
          <div style="margin:10px 0;padding:10px;background:#0a1929;border-left:3px solid #409eff">
            <p style="margin:5px 0;font-size:13px;color:#409eff"><strong>步骤1：检查环境</strong></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 确认已安装Python 3.x（打开CMD输入：python --version）</p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 确认当前在项目根目录：D:\PVF_WEB</p>
          </div>
          
          <div style="margin:10px 0;padding:10px;background:#0a1929;border-left:3px solid #409eff">
            <p style="margin:5px 0;font-size:13px;color:#409eff"><strong>步骤2：检查文件</strong></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 确认Python脚本存在：{{executionDialogScript}}</p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 确认依赖文件存在（根据具体步骤而定）</p>
          </div>
          
          <div style="margin:10px 0;padding:10px;background:#0a1929;border-left:3px solid #409eff">
            <p style="margin:5px 0;font-size:13px;color:#409eff"><strong>步骤3：打开命令行</strong></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 按 Win+R，输入 cmd，回车</p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 或在项目根目录按住Shift+右键，选择"在此处打开命令窗口"</p>
          </div>
          
          <div style="margin:10px 0;padding:10px;background:#0a1929;border-left:3px solid #409eff">
            <p style="margin:5px 0;font-size:13px;color:#409eff"><strong>步骤4：切换到项目目录</strong></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 输入命令：<code style="background:#1e3a5f;padding:2px 6px;border-radius:3px">cd /d D:\PVF_WEB</code></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 按回车确认</p>
          </div>
          
          <div style="margin:10px 0;padding:10px;background:#0a1929;border-left:3px solid #67c23a">
            <p style="margin:5px 0;font-size:13px;color:#67c23a"><strong>步骤5：执行Python脚本</strong></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 输入命令：<code style="background:#1e3a5f;padding:2px 6px;border-radius:3px">{{executionDialogCommand}}</code></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 按回车执行</p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 等待执行完成，查看输出信息</p>
          </div>
          
          <div style="margin:10px 0;padding:10px;background:#0a1929;border-left:3px solid #409eff">
            <p style="margin:5px 0;font-size:13px;color:#409eff"><strong>步骤6：查看结果</strong></p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 执行成功后，返回页面点击"读取结果"按钮</p>
            <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 输出文件位置：{{executionDialogOutput}}</p>
          </div>
        </div>
        
        <div style="margin-top:15px;padding:10px;background:#1e3a5f;border-radius:4px;border:1px solid #e6a23c">
          <p style="margin:0;font-size:13px;color:#e6a23c"><strong>⚠️ 常见问题：</strong></p>
          <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 提示"python不是内部或外部命令"：Python未安装或未添加到环境变量</p>
          <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 提示"找不到文件"：当前目录不正确，请确认在D:\PVF_WEB目录</p>
          <p style="margin:5px 0 5px 20px;font-size:12px;color:#fff">• 脚本执行报错：检查依赖文件是否存在，查看错误信息</p>
        </div>
      </div>
    </el-dialog>
    
    <!-- 步骤3详细差异报告对话框 -->
    <el-dialog v-model="step3DetailDialogVisible" title="详细差异报告" width="90%" top="5vh">
      <div v-if="step3Result" style="padding:10px">
        <!-- 统计摘要 -->
        <el-card style="margin-bottom:20px;background:#1e3a5f">
          <h3 style="margin:0 0 10px 0;color:#409eff">📊 统计摘要</h3>
          <el-row :gutter="20">
            <el-col :span="6">
              <div style="text-align:center;padding:10px;background:#0a1929;border-radius:4px">
                <div style="font-size:24px;color:#1976d2;font-weight:bold">{{step3Result.data.summary.db_table_count}}</div>
                <div style="color:#909399;font-size:12px;margin-top:5px">数据库表数</div>
              </div>
            </el-col>
            <el-col :span="6">
              <div style="text-align:center;padding:10px;background:#0a1929;border-radius:4px">
                <div style="font-size:24px;color:#67c23a;font-weight:bold">{{step3Result.data.summary.entity_table_count}}</div>
                <div style="color:#909399;font-size:12px;margin-top:5px">Entity类数</div>
              </div>
            </el-col>
            <el-col :span="6">
              <div style="text-align:center;padding:10px;background:#0a1929;border-radius:4px">
                <div style="font-size:24px;color:#e6a23c;font-weight:bold">{{step3Result.data.summary.entity_missing_field_count}}</div>
                <div style="color:#909399;font-size:12px;margin-top:5px">字段差异数</div>
              </div>
            </el-col>
            <el-col :span="6">
              <div style="text-align:center;padding:10px;background:#0a1929;border-radius:4px">
                <div style="font-size:24px;color:#f56c6c;font-weight:bold">{{step3Result.data.summary.entity_missing_table_count}}</div>
                <div style="color:#909399;font-size:12px;margin-top:5px">表差异数</div>
              </div>
            </el-col>
          </el-row>
        </el-card>
        
        <!-- 第一部分：字段差异修正指南 -->
        <el-card style="margin-bottom:20px;background:#1e3a5f;border:2px solid #e6a23c">
          <h3 style="margin:0 0 15px 0;color:#e6a23c">📝 第一部分：字段差异修正指南（修改Entity类和Mapper.xml）</h3>
          <el-alert type="warning" :closable="false" style="margin-bottom:15px">
            <template #title>
              <span style="font-size:14px">以下表的Entity类字段与数据库不一致，需要修改Entity类中的字段定义和Mapper.xml中的SQL语句</span>
            </template>
          </el-alert>
          
          <el-table :data="step3Result.data.missing_in_entity.fields" style="margin-top:15px" max-height="400">
            <el-table-column type="index" label="序号" width="60"/>
            <el-table-column prop="table_name" label="表名（Entity类）" width="300">
              <template #default="scope">
                <span style="color:#e6a23c;font-weight:bold">{{scope.row.table_name}}</span>
              </template>
            </el-table-column>
            <el-table-column label="Entity类路径" width="350">
              <template #default="scope">
                <span style="font-size:12px;color:#909399">entity/{{tableToClassName(scope.row.table_name)}}.java</span>
              </template>
            </el-table-column>
            <el-table-column prop="missing_count" label="缺少字段数" width="100">
              <template #default="scope">
                <el-tag type="danger" size="small">{{scope.row.missing_count}}</el-tag>
              </template>
            </el-table-column>
            <el-table-column label="需要添加的字段" min-width="300">
              <template #default="scope">
                <div style="max-height:100px;overflow-y:auto">
                  <el-tag v-for="field in scope.row.missing_fields" :key="field" size="small" style="margin:2px" type="warning">
                    {{field}}
                  </el-tag>
                </div>
              </template>
            </el-table-column>
            <el-table-column label="修改说明" width="200">
              <template #default="scope">
                <div style="font-size:12px;color:#fff">
                  <div>1. 在Entity类中添加字段</div>
                  <div>2. 修改Mapper.xml的SQL</div>
                  <div>3. 确保字段名一致</div>
                </div>
              </template>
            </el-table-column>
          </el-table>
          
          <div v-if="!step3Result.data.missing_in_entity.fields.length" style="text-align:center;padding:20px;color:#67c23a">
            ✓ 所有Entity类的字段都与数据库一致
          </div>
        </el-card>
        
        <!-- 第二部分：表差异统计 -->
        <el-card style="background:#1e3a5f;border:2px solid #409eff">
          <h3 style="margin:0 0 15px 0;color:#409eff">📊 第二部分：表差异统计</h3>
          
          <!-- 2.1 Entity类缺少的表 -->
          <div v-if="step3Result.data.missing_in_entity.tables.length" style="margin-bottom:20px">
            <h4 style="color:#f56c6c;margin:0 0 10px 0">🔴 数据库有但Entity类缺少的表 ({{step3Result.data.missing_in_entity.tables.length}})</h4>
            <el-alert type="error" :closable="false" style="margin-bottom:10px">
              <template #title>
                <span style="font-size:13px">这些表在数据库中存在，但没有对应的Entity类，如需使用需创建Entity类</span>
              </template>
            </el-alert>
            <el-table :data="step3Result.data.missing_in_entity.tables" max-height="300">
              <el-table-column type="index" label="序号" width="60"/>
              <el-table-column prop="table_name" label="表名" width="300">
                <template #default="scope">
                  <span style="color:#f56c6c;font-weight:bold">{{scope.row.table_name}}</span>
                </template>
              </el-table-column>
              <el-table-column prop="field_count" label="字段数" width="100"/>
              <el-table-column label="字段列表" min-width="400">
                <template #default="scope">
                  <div style="max-height:80px;overflow-y:auto;font-size:12px;color:#909399">
                    {{scope.row.fields.join(', ')}}
                  </div>
                </template>
              </el-table-column>
              <el-table-column label="建议操作" width="150">
                <template #default="scope">
                  <span style="font-size:12px;color:#909399">创建Entity类（可选）</span>
                </template>
              </el-table-column>
            </el-table>
          </div>
          
          <!-- 2.2 数据库缺少的表 -->
          <div v-if="step3Result.data.missing_in_database.tables.length">
            <h4 style="color:#67c23a;margin:0 0 10px 0">🟢 Entity类有但数据库缺少的表 ({{step3Result.data.missing_in_database.tables.length}})</h4>
            <el-alert type="success" :closable="false" style="margin-bottom:10px">
              <template #title>
                <span style="font-size:13px">这些Entity类在程序中定义，但数据库中不存在对应的表</span>
              </template>
            </el-alert>
            <el-table :data="step3Result.data.missing_in_database.tables" max-height="300">
              <el-table-column type="index" label="序号" width="60"/>
              <el-table-column prop="table_name" label="表名（Entity类）" width="300">
                <template #default="scope">
                  <span style="color:#67c23a;font-weight:bold">{{scope.row.table_name}}</span>
                </template>
              </el-table-column>
              <el-table-column prop="field_count" label="字段数" width="100"/>
              <el-table-column label="字段列表" min-width="400">
                <template #default="scope">
                  <div style="max-height:80px;overflow-y:auto;font-size:12px;color:#909399">
                    {{scope.row.fields.join(', ')}}
                  </div>
                </template>
              </el-table-column>
              <el-table-column label="建议操作" width="150">
                <template #default="scope">
                  <span style="font-size:12px;color:#909399">在数据库中创建表</span>
                </template>
              </el-table-column>
            </el-table>
          </div>
          
          <div v-if="!step3Result.data.missing_in_entity.tables.length && !step3Result.data.missing_in_database.tables.length" style="text-align:center;padding:20px;color:#67c23a">
            ✓ 表级别完全一致
          </div>
        </el-card>
      </div>
    </el-dialog>
  </div>
</template>

<script setup>
import{ref,computed}from'vue';import{ElMessage,ElMessageBox}from'element-plus';import{UploadFilled}from'@element-plus/icons-vue';import request from'@/utils/request';
const activeTab=ref('create'),loading=ref(false),sqlFile=ref(null),logs=ref([]),compareResult=ref(null),tables=ref([]),backupTable=ref(''),backupYear=ref('2025');
const selectedMissingTables=ref([]),selectedMissingFields=ref([]),operationLogs=ref([]);

// 逻辑2相关变量
const showLogic2=ref(false);
const step0Loading=ref(false),step1Loading=ref(false),step2Loading=ref(false),step3Loading=ref(false),step4Loading=ref(false);
const step0Result=ref(null),step1Result=ref(null),step2Result=ref(null),step3Result=ref(null),step4Result=ref(null);
const step0DetailVisible=ref(false),step1DetailVisible=ref(false),step2DetailVisible=ref(false),step3DetailVisible=ref(false),step4DetailVisible=ref(false);

// 执行模式对话框
const executionDialogVisible=ref(false);
const executionDialogTitle=ref('');
const executionDialogDesc=ref('');
const executionDialogScript=ref('');
const executionDialogCommand=ref('');
const executionDialogOutput=ref('');
const currentStep=ref('');

// 步骤3详细差异报告对话框
const step3DetailDialogVisible=ref(false);

// 计算差异总数
const totalDiffCount=computed(()=>{
  if(!compareResult.value)return 0;
  return (compareResult.value.missingTablesInDb?.length||0)+
         (compareResult.value.missingFieldsInDb?.length||0)+
         (compareResult.value.extraTablesInDb?.length||0)+
         (compareResult.value.extraFieldsInDb?.length||0);
});

const handleFileChange=(file)=>{sqlFile.value=file.raw;};

const executeSql=async()=>{
  if(!sqlFile.value)return ElMessage.warning('请选择SQL文件');
  loading.value=true;logs.value=[];
  const formData=new FormData();formData.append('file',sqlFile.value);
  try{
    const r=await request.post('/api/database/execute-sql',formData,{headers:{'Content-Type':'multipart/form-data'}});
    if(r.success){
      ElMessage.success(`执行完成: 成功${r.successCount}条, 失败${r.failedCount}条`);
      logs.value=r.logs;
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('执行失败');
  }finally{
    loading.value=false;
  }
};

const compareStructure=async()=>{
  loading.value=true;compareResult.value=null;operationLogs.value=[];
  selectedMissingTables.value=[];selectedMissingFields.value=[];
  try{
    const r=await request.get('/api/database/compare-structure');
    if(r.success){
      compareResult.value=r;
      ElMessage.success('对比完成');
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('对比失败');
  }finally{
    loading.value=false;
  }
};

const handleMissingTableSelection=(selection)=>{
  selectedMissingTables.value=selection;
};

const handleMissingFieldSelection=(selection)=>{
  selectedMissingFields.value=selection;
};

const selectAllMissingTables=()=>{
  selectedMissingTables.value=compareResult.value.missingTablesInDb;
};

const selectAllMissingFields=()=>{
  selectedMissingFields.value=compareResult.value.missingFieldsInDb;
};

const createSelectedTables=async()=>{
  if(!selectedMissingTables.value.length)return ElMessage.warning('请选择要创建的表');
  try{
    await ElMessageBox.confirm(`确定要创建 ${selectedMissingTables.value.length} 张表吗？`, '确认操作', {type:'warning'});
  }catch{return;}
  
  loading.value=true;operationLogs.value=[];
  try{
    const tableNames=selectedMissingTables.value.map(t=>t.tableName);
    const r=await request.post('/api/database/create-missing-tables',{tableNames});
    if(r.success){
      ElMessage.success(`创建完成: 成功${r.successCount}张, 失败${r.failedCount}张`);
      operationLogs.value=r.logs;
      compareStructure();
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('创建失败');
  }finally{
    loading.value=false;
  }
};

const addSelectedFields=async()=>{
  if(!selectedMissingFields.value.length)return ElMessage.warning('请选择要添加字段的表');
  try{
    await ElMessageBox.confirm(`确定要为 ${selectedMissingFields.value.length} 张表添加缺失字段吗？`, '确认操作', {type:'warning'});
  }catch{return;}
  
  loading.value=true;operationLogs.value=[];
  try{
    const r=await request.post('/api/database/add-missing-fields',{items:selectedMissingFields.value});
    if(r.success){
      ElMessage.success(`添加完成: 成功${r.successCount}个字段, 失败${r.failedCount}个字段`);
      operationLogs.value=r.logs;
      compareStructure();
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('添加失败');
  }finally{
    loading.value=false;
  }
};

const loadTables=async()=>{
  loading.value=true;
  try{
    const r=await request.get('/api/database/tables');
    if(r.success){
      tables.value=r.tables;
      ElMessage.success('加载成功');
    }
  }catch(e){
    ElMessage.error('加载失败');
  }finally{
    loading.value=false;
  }
};

const backupTableAction=async()=>{
  if(!backupTable.value||!backupYear.value)return ElMessage.warning('请填写完整');
  loading.value=true;
  try{
    const r=await request.post('/api/database/backup-table',{tableName:backupTable.value,year:backupYear.value});
    if(r.success){
      ElMessage.success(r.message);
      loadTables();
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('备份失败');
  }finally{
    loading.value=false;
  }
};

// ========== 逻辑2方法 ==========
const showLogic2Steps=()=>{
  showLogic2.value=!showLogic2.value;
  compareResult.value=null;
};

// 步骤0：环境检查
const checkEnvironment=async()=>{
  step0Loading.value=true;step0Result.value=null;
  try{
    const r=await request.get('/api/database/version-update/step0-check-env');
    if(r.success){
      step0Result.value=r;
      if(r.allPass){
        ElMessage.success('环境检查通过');
      }else{
        ElMessage.warning('环境检查未通过，请查看详情');
      }
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('检查失败');
  }finally{
    step0Loading.value=false;
  }
};

// 显示执行模式对话框
const showExecutionDialog=(step)=>{
  currentStep.value=step;
  const configs={
    step2:{
      title:'步骤2：扫描Entity类 - 执行模式',
      desc:'扫描my-project-backend/src/main/java/com/myproject/entity目录下所有.java文件，提取@TableName注解的表名和字段信息，生成entity-tables.json文件。',
      script:'scan_entity_tables.py',
      command:'python scan_entity_tables.py',
      output:'my-project-backend/src/main/resources/entity-tables.json'
    },
    step3:{
      title:'步骤3：对比差异 - 执行模式',
      desc:'对比database-alltables.json（数据库实际结构）和entity-tables.json（Entity类定义），生成差异报告JSON和修改指南Markdown文档。',
      script:'compare_tables.py',
      command:'python compare_tables.py',
      output:'my-project-backend/src/main/resources/tables-diff-report.json 和 doc/02-实现方案/02_10/Entity修改指南_自动生成.md'
    }
  };
  const config=configs[step];
  executionDialogTitle.value=config.title;
  executionDialogDesc.value=config.desc;
  executionDialogScript.value=config.script;
  executionDialogCommand.value=config.command;
  executionDialogOutput.value=config.output;
  executionDialogVisible.value=true;
};

// 自动执行
const executeAuto=async()=>{
  executionDialogVisible.value=false;
  if(currentStep.value==='step2'){
    await executeStep2Auto();
  }else if(currentStep.value==='step3'){
    await executeStep3Auto();
  }
};

// 步骤1：提取数据库表结构
const executeStep1=async()=>{
  step1Loading.value=true;step1Result.value=null;
  try{
    const r=await request.post('/api/database/version-update/step1-extract-db');
    if(r.success){
      step1Result.value=r;
      ElMessage.success(r.message);
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('执行失败');
  }finally{
    step1Loading.value=false;
  }
};

const exportStep1Result=()=>{
  if(!step1Result.value)return;
  const blob=new Blob([JSON.stringify(step1Result.value.data,null,2)],{type:'application/json'});
  const url=URL.createObjectURL(blob);
  const a=document.createElement('a');
  a.href=url;
  a.download='database-alltables.json';
  a.click();
  URL.revokeObjectURL(url);
  ElMessage.success('导出成功');
};

// 步骤2：扫描Entity类（自动执行）
const executeStep2Auto=async()=>{
  step2Loading.value=true;step2Result.value=null;
  try{
    const r=await request.post('/api/database/version-update/step2-execute');
    if(r.success){
      step2Result.value=r;
      ElMessage.success(r.message);
    }else{
      ElMessage.error(r.message||'执行失败，请使用手动模式');
    }
  }catch(e){
    ElMessage.error('执行失败，请使用手动模式');
  }finally{
    step2Loading.value=false;
  }
};

// 步骤2：读取结果（手动执行后）
const readStep2Result=async()=>{
  step2Loading.value=true;step2Result.value=null;
  try{
    const r=await request.get('/api/database/version-update/step2-read-entity');
    if(r.success){
      step2Result.value=r;
      ElMessage.success(r.message);
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('读取失败');
  }finally{
    step2Loading.value=false;
  }
};

const exportStep2Result=()=>{
  if(!step2Result.value)return;
  const blob=new Blob([JSON.stringify(step2Result.value.data,null,2)],{type:'application/json'});
  const url=URL.createObjectURL(blob);
  const a=document.createElement('a');
  a.href=url;
  a.download='entity-tables.json';
  a.click();
  URL.revokeObjectURL(url);
  ElMessage.success('导出成功');
};

// 步骤3：对比差异（自动执行）
const executeStep3Auto=async()=>{
  step3Loading.value=true;step3Result.value=null;
  try{
    const r=await request.post('/api/database/version-update/step3-execute');
    if(r.success){
      step3Result.value=r;
      ElMessage.success('对比完成');
    }else{
      ElMessage.error(r.message||'执行失败，请使用手动模式');
    }
  }catch(e){
    ElMessage.error('执行失败，请使用手动模式');
  }finally{
    step3Loading.value=false;
  }
};

// 步骤3：读取结果（手动执行后）
const readStep3Result=async()=>{
  step3Loading.value=true;step3Result.value=null;
  try{
    const r=await request.get('/api/database/version-update/step3-read-diff');
    if(r.success){
      step3Result.value=r;
      ElMessage.success('读取成功');
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('读取失败');
  }finally{
    step3Loading.value=false;
  }
};

const exportStep3Result=()=>{
  if(!step3Result.value)return;
  const blob=new Blob([JSON.stringify(step3Result.value.data,null,2)],{type:'application/json'});
  const url=URL.createObjectURL(blob);
  const a=document.createElement('a');
  a.href=url;
  a.download='tables-diff-report.json';
  a.click();
  URL.revokeObjectURL(url);
  ElMessage.success('导出成功');
};

// 步骤4：再次检测
const executeStep4=async()=>{
  step4Loading.value=true;step4Result.value=null;
  try{
    const r=await request.get('/api/database/version-update/step4-verify');
    if(r.success){
      const totalDiff=(r.missingTablesInDb?.length||0)+(r.missingFieldsInDb?.length||0)+
                      (r.extraTablesInDb?.length||0)+(r.extraFieldsInDb?.length||0);
      step4Result.value={totalDiff,data:r};
      if(totalDiff===0){
        ElMessage.success('验证通过！数据库与Entity类完全一致');
      }else{
        ElMessage.warning(`仍有 ${totalDiff} 项差异，请继续修改`);
      }
    }else{
      ElMessage.error(r.message);
    }
  }catch(e){
    ElMessage.error('验证失败');
  }finally{
    step4Loading.value=false;
  }
};

// 显示步骤3详细差异报告
const showStep3DetailDialog=()=>{
  step3DetailDialogVisible.value=true;
};

// 表名转类名
const tableToClassName=(tableName)=>{
  const parts=tableName.split('_');
  return parts.map(p=>p.charAt(0).toUpperCase()+p.slice(1).toLowerCase()).join('');
};
</script>

<style scoped>
.db-manage{padding:20px;background:#0a1929;min-height:100vh;}
:deep(.el-card){background:#0a1929;border-color:#1e3a5f;color:#fff;}
:deep(.el-tabs__item){color:#999;}
:deep(.el-tabs__item.is-active){color:#1976d2;}
:deep(.el-upload-dragger){background:#1e3a5f;border-color:#1976d2;}
:deep(.el-table){background:#0a1929;color:#fff;}
:deep(.el-table th){background:#1e3a5f;color:#fff;}
:deep(.el-table td){background:#0a1929;border-color:#1e3a5f;}
</style>
