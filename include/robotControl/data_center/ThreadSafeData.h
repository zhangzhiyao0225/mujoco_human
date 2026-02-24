#pragma once

#include <mutex>
#include <shared_mutex>

/**
 * @brief 线程安全的数据包装类
 * @tparam T 数据类型
 * 
 * 使用读写锁（shared_mutex）实现多读单写的线程安全访问
 * 读操作使用共享锁，写操作使用独占锁
 * 
 * 支持手动加锁解锁方式，便于调试：
 *   LockWrite();
 *   GetPtr()->field = value;
 *   UnlockWrite();
 */
template<typename T>
class ThreadSafeData
{
public:
    ThreadSafeData() = default;
    
    explicit ThreadSafeData(const T& value) : data_(value) {}
    
    explicit ThreadSafeData(T&& value) : data_(std::move(value)) {}
    
    /**
     * @brief 获取写锁（独占锁）
     * 调用后可以安全地修改数据，必须配合 UnlockWrite() 使用
     */
    void LockWrite()
    {
        mutex_.lock();
    }
    
    /**
     * @brief 释放写锁
     * 必须在 LockWrite() 后调用
     */
    void UnlockWrite()
    {
        mutex_.unlock();
    }
    
    /**
     * @brief 获取读锁（共享锁）
     * 调用后可以安全地读取数据，必须配合 UnlockRead() 使用
     */
    void LockRead() const
    {
        mutex_.lock_shared();
    }
    
    /**
     * @brief 释放读锁
     * 必须在 LockRead() 后调用
     */
    void UnlockRead() const
    {
        mutex_.unlock_shared();
    }
    
    /**
     * @brief 获取数据指针（用于手动加锁后的访问）
     * @return 数据指针
     * 
     * 使用前必须先调用 LockWrite() 或 LockRead()
     * 使用后必须调用对应的 UnlockWrite() 或 UnlockRead()
     * 
     * 示例：
     *   data.LockWrite();
     *   data.GetPtr()->field = value;
     *   data.UnlockWrite();
     */
    T* GetPtr()
    {
        return &data_;
    }
    
    /**
     * @brief 获取数据常量指针（用于手动加锁后的只读访问）
     * @return 数据常量指针
     */
    const T* GetPtr() const
    {
        return &data_;
    }
    
    /**
     * @brief 读取数据（只读访问，自动加锁解锁）
     * @return 数据的副本
     * 
     * 便捷方法，内部自动加锁解锁
     */
    T read() const
    {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return data_;
    }
    
    /**
     * @brief 写入数据（写访问，自动加锁解锁）
     * @param value 要写入的值
     * 
     * 便捷方法，内部自动加锁解锁
     */
    void write(const T& value)
    {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        data_ = value;
    }
    
    /**
     * @brief 移动写入数据（写访问，自动加锁解锁）
     * @param value 要写入的值（右值引用）
     * 
     * 便捷方法，内部自动加锁解锁
     */
    void write(T&& value)
    {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        data_ = std::move(value);
    }

private:
    mutable std::shared_mutex mutex_;  // mutable 允许在 const 方法中使用
    T data_;
};
