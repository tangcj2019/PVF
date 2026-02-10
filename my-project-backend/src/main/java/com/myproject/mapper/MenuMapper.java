package com.myproject.mapper;

import com.myproject.entity.Menu;
import org.apache.ibatis.annotations.*;

import java.util.List;

@Mapper
public interface MenuMapper {

    /**
     * 查询所有菜单
     */
    @Select("SELECT * FROM sys_menu ORDER BY sort_order ASC")
    List<Menu> selectAllMenus();

    /**
     * 根据父ID查询子菜单
     */
    @Select("SELECT * FROM sys_menu WHERE parent_id = #{parentId} ORDER BY sort_order ASC")
    List<Menu> selectMenusByParentId(Integer parentId);

    /**
     * 根据ID查询菜单
     */
    @Select("SELECT * FROM sys_menu WHERE id = #{id}")
    Menu selectMenuById(Integer id);

    /**
     * 插入菜单
     */
    @Insert("INSERT INTO sys_menu (parent_id, menu_name, menu_name_zh, menu_name_en, menu_path, " +
            "component_path, icon, sort_order, menu_type, visible, status, perms, remark, created_by) " +
            "VALUES (#{parentId}, #{menuName}, #{menuNameZh}, #{menuNameEn}, #{menuPath}, " +
            "#{componentPath}, #{icon}, #{sortOrder}, #{menuType}, #{visible}, #{status}, #{perms}, #{remark}, #{createdBy})")
    @Options(useGeneratedKeys = true, keyProperty = "id")
    int insertMenu(Menu menu);

    /**
     * 更新菜单
     */
    @Update("UPDATE sys_menu SET parent_id = #{parentId}, menu_name = #{menuName}, " +
            "menu_name_zh = #{menuNameZh}, menu_name_en = #{menuNameEn}, menu_path = #{menuPath}, " +
            "component_path = #{componentPath}, icon = #{icon}, sort_order = #{sortOrder}, " +
            "menu_type = #{menuType}, visible = #{visible}, status = #{status}, perms = #{perms}, " +
            "remark = #{remark}, updated_by = #{updatedBy} WHERE id = #{id}")
    int updateMenu(Menu menu);

    /**
     * 删除菜单
     */
    @Delete("DELETE FROM sys_menu WHERE id = #{id}")
    int deleteMenuById(Integer id);

    /**
     * 查询一级菜单（父ID为0）
     */
    @Select("SELECT * FROM sys_menu WHERE parent_id = 0 ORDER BY sort_order ASC")
    List<Menu> selectRootMenus();
}
