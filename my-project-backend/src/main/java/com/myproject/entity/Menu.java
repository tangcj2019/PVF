package com.myproject.entity;

import lombok.Data;
import java.time.LocalDateTime;

@Data
public class Menu {
    private Integer id;
    private Integer parentId;
    private String menuName;
    private String menuNameZh;
    private String menuNameEn;
    private String menuPath;
    private String componentPath;
    private String icon;
    private Integer sortOrder;
    private String menuType;
    private Integer visible;
    private Integer status;
    private String perms;
    private String remark;
    private String createdBy;
    private LocalDateTime createdAt;
    private String updatedBy;
    private LocalDateTime updatedAt;
}
