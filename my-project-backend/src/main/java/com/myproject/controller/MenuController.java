package com.myproject.controller;

import com.alibaba.fastjson2.JSONArray;
import com.alibaba.fastjson2.JSONObject;
import com.myproject.entity.Menu;
import com.myproject.entity.RestBean;
import com.myproject.entity.SysRolePermission;
import com.myproject.mapper.MenuMapper;
import com.myproject.mapper.RolePermissionMapper;
import com.myproject.utils.JwtUtils;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;

import java.util.ArrayList;
import java.util.List;
import java.util.Set;
import java.util.stream.Collectors;

@RestController
@CrossOrigin
@RequestMapping("/api/menu")
public class MenuController {

    @Autowired
    private MenuMapper menuMapper;
    
    @Autowired
    private RolePermissionMapper rolePermissionMapper;

    /**
     * 获取菜单树结构（根据用户角色过滤）
     * 返回格式：一级菜单包含children数组
     */
    @GetMapping("/tree")
    public RestBean<JSONArray> getMenuTree(@RequestHeader(value = "Authorization", required = false) String authHeader) {
        System.out.println("\n--- 获取菜单树 ---");
        try {
            // 从token获取用户角色
            String role = "admin"; // 默认admin
            if (authHeader != null && authHeader.startsWith("Bearer ")) {
                String token = authHeader.substring(7);
                role = JwtUtils.getRoleFromToken(token);
                System.out.println("用户角色: " + role);
            }
            
            // 查询所有一级菜单
            List<Menu> rootMenus = menuMapper.selectRootMenus();
            
            // 如果是admin，返回所有菜单
            if ("admin".equals(role)) {
                return buildMenuTree(rootMenus);
            }
            
            // 非admin用户，根据权限过滤菜单
            List<SysRolePermission> permissions = rolePermissionMapper.selectPermissionsByRole(role);
            Set<Integer> allowedMenuIds = permissions.stream()
                    .filter(p -> p.getCanView() == 1)
                    .map(SysRolePermission::getMenuId)
                    .collect(Collectors.toSet());
            
            System.out.println("允许访问的菜单ID: " + allowedMenuIds);
            
            // 过滤一级菜单
            List<Menu> filteredRootMenus = new ArrayList<>();
            for (Menu rootMenu : rootMenus) {
                // 检查一级菜单或其子菜单是否有权限
                List<Menu> children = menuMapper.selectMenusByParentId(rootMenu.getId());
                List<Menu> filteredChildren = children.stream()
                        .filter(child -> allowedMenuIds.contains(child.getId()))
                        .collect(Collectors.toList());
                
                // 如果有可访问的子菜单，或者一级菜单本身有权限，则保留
                if (!filteredChildren.isEmpty() || allowedMenuIds.contains(rootMenu.getId())) {
                    filteredRootMenus.add(rootMenu);
                }
            }
            
            return buildMenuTreeWithFilter(filteredRootMenus, allowedMenuIds);
            
        } catch (Exception e) {
            System.err.println("获取菜单树失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, new JSONArray());
        }
    }
    
    /**
     * 构建完整菜单树（admin用户）
     */
    private RestBean<JSONArray> buildMenuTree(List<Menu> rootMenus) {
        JSONArray menuTree = new JSONArray();
        
        for (Menu rootMenu : rootMenus) {
            JSONObject menuNode = convertMenuToJson(rootMenu);
            
            // 查询子菜单
            List<Menu> children = menuMapper.selectMenusByParentId(rootMenu.getId());
            if (!children.isEmpty()) {
                JSONArray childrenArray = new JSONArray();
                for (Menu child : children) {
                    childrenArray.add(convertMenuToJson(child));
                }
                menuNode.put("children", childrenArray);
            }
            
            menuTree.add(menuNode);
        }
        
        System.out.println("返回菜单数: " + menuTree.size());
        return RestBean.success(menuTree);
    }
    
    /**
     * 构建过滤后的菜单树（普通用户）
     */
    private RestBean<JSONArray> buildMenuTreeWithFilter(List<Menu> rootMenus, Set<Integer> allowedMenuIds) {
        JSONArray menuTree = new JSONArray();
        
        for (Menu rootMenu : rootMenus) {
            JSONObject menuNode = convertMenuToJson(rootMenu);
            
            // 查询并过滤子菜单
            List<Menu> children = menuMapper.selectMenusByParentId(rootMenu.getId());
            List<Menu> filteredChildren = children.stream()
                    .filter(child -> allowedMenuIds.contains(child.getId()))
                    .collect(Collectors.toList());
            
            if (!filteredChildren.isEmpty()) {
                JSONArray childrenArray = new JSONArray();
                for (Menu child : filteredChildren) {
                    childrenArray.add(convertMenuToJson(child));
                }
                menuNode.put("children", childrenArray);
            }
            
            menuTree.add(menuNode);
        }
        
        System.out.println("返回过滤后菜单数: " + menuTree.size());
        return RestBean.success(menuTree);
    }

    /**
     * 获取所有菜单列表（扁平结构）
     */
    @GetMapping("/list")
    public RestBean<List<Menu>> getAllMenus() {
        System.out.println("\n--- 获取所有菜单 ---");
        try {
            List<Menu> menus = menuMapper.selectAllMenus();
            System.out.println("返回菜单数: " + menus.size());
            return RestBean.success(menus);
        } catch (Exception e) {
            System.err.println("获取菜单列表失败: " + e.getMessage());
            e.printStackTrace();
            List<Menu> emptyList = new java.util.ArrayList<>();
            return RestBean.failure(500, emptyList);
        }
    }

    /**
     * 根据ID获取菜单
     */
    @GetMapping("/{id}")
    public RestBean<Menu> getMenuById(@PathVariable Integer id) {
        System.out.println("\n--- 获取菜单详情 ---");
        System.out.println("菜单ID: " + id);
        try {
            Menu menu = menuMapper.selectMenuById(id);
            if (menu == null) {
                return RestBean.failure(404, new Menu());
            }
            return RestBean.success(menu);
        } catch (Exception e) {
            System.err.println("获取菜单失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, new Menu());
        }
    }

    /**
     * 创建菜单
     */
    @PostMapping("/create")
    public RestBean<Menu> createMenu(@RequestBody Menu menu) {
        System.out.println("\n--- 创建菜单 ---");
        System.out.println("菜单名称: " + menu.getMenuNameZh());
        try {
            menu.setCreatedBy("admin");
            int result = menuMapper.insertMenu(menu);
            if (result > 0) {
                System.out.println("创建成功，ID: " + menu.getId());
                return RestBean.success(menu);
            }
            return RestBean.failure(500, new Menu());
        } catch (Exception e) {
            System.err.println("创建菜单失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, new Menu());
        }
    }

    /**
     * 更新菜单
     */
    @PutMapping("/update")
    public RestBean<String> updateMenu(@RequestBody Menu menu) {
        System.out.println("\n--- 更新菜单 ---");
        System.out.println("菜单ID: " + menu.getId());
        try {
            menu.setUpdatedBy("admin");
            int result = menuMapper.updateMenu(menu);
            if (result > 0) {
                System.out.println("更新成功");
                return RestBean.success("更新成功");
            }
            return RestBean.failure(404, "菜单不存在");
        } catch (Exception e) {
            System.err.println("更新菜单失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "更新失败");
        }
    }

    /**
     * 删除菜单
     */
    @DeleteMapping("/delete/{id}")
    public RestBean<String> deleteMenu(@PathVariable Integer id) {
        System.out.println("\n--- 删除菜单 ---");
        System.out.println("菜单ID: " + id);
        try {
            // 检查是否有子菜单
            List<Menu> children = menuMapper.selectMenusByParentId(id);
            if (!children.isEmpty()) {
                return RestBean.failure(400, "该菜单下有子菜单，无法删除");
            }
            
            int result = menuMapper.deleteMenuById(id);
            if (result > 0) {
                System.out.println("删除成功");
                return RestBean.success("删除成功");
            }
            return RestBean.failure(404, "菜单不存在");
        } catch (Exception e) {
            System.err.println("删除菜单失败: " + e.getMessage());
            e.printStackTrace();
            return RestBean.failure(500, "删除失败");
        }
    }

    /**
     * 将Menu对象转换为JSON对象
     */
    private JSONObject convertMenuToJson(Menu menu) {
        JSONObject json = new JSONObject();
        json.put("id", menu.getId());
        json.put("parentId", menu.getParentId());
        json.put("menuName", menu.getMenuName());
        json.put("menuNameZh", menu.getMenuNameZh());
        json.put("menuNameEn", menu.getMenuNameEn());
        json.put("menuPath", menu.getMenuPath());
        json.put("componentPath", menu.getComponentPath());
        json.put("icon", menu.getIcon());
        json.put("sortOrder", menu.getSortOrder());
        json.put("menuType", menu.getMenuType());
        json.put("visible", menu.getVisible());
        json.put("status", menu.getStatus());
        json.put("perms", menu.getPerms());
        json.put("remark", menu.getRemark());
        return json;
    }
}
