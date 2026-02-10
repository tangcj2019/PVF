package com.myproject.entity;

import lombok.Data;

@Data
public class RestBean<T> {
    private int status;
    private boolean success;
    private T data;
    private String message;

    private RestBean(int status, boolean success, T data, String message) {
        this.status = status;
        this.success = success;
        this.data = data;
        this.message = message;
    }

    public static <T> RestBean<T> success() {
        return new RestBean<>(200, true, null, "操作成功");
    }

    public static <T> RestBean<T> success(T data) {
        return new RestBean<>(200, true, data, "操作成功");
    }

    public static <T> RestBean<T> success(T data, String message) {
        return new RestBean<>(200, true, data, message);
    }

    public static <T> RestBean<T> failure(int status) {
        return new RestBean<>(status, false, null, "操作失败");
    }

    public static <T> RestBean<T> failure(int status, T data) {
        return new RestBean<>(status, false, data, "操作失败");
    }

    public static <T> RestBean<T> failure(int status, String message) {
        return new RestBean<>(status, false, null, message);
    }

    public static <T> RestBean<T> failure(int status, T data, String message) {
        return new RestBean<>(status, false, data, message);
    }
}