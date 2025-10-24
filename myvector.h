#pragma once
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>
// Я старался сделать нормально. В итоге этот вектор безопасен но не умеет работать с классами
// которые не default constructible, все методы бороться с эти оказались еще хуже, и мне не
// понравилось, поэтому мой вектор не работает, но лишь иногда
template <typename T>
class Vector {
public:
    using Iterator = T *;
    using ConstIterator = const T *;
    using ValueType = T;
    using SizeType = size_t;
    using DifferenceType = std::ptrdiff_t;
    using Reference = ValueType &;
    using ConstReference = const ValueType &;
    using ReverseIterator = std::reverse_iterator<Iterator>;
    using ConstReverseIterator = std::reverse_iterator<ConstIterator>;

    // ctrs
    Vector() = default;

    explicit Vector(size_t count)
        : data_(std::make_unique<ValueType[]>(count)), size_(count), capacity_(count) {
        for (size_t i = 0; i < count; ++i) {
            data_[i] = T();
        }
    }

    Vector(size_t count, const T &value)
        : data_(std::make_unique<ValueType[]>(count)), size_(count), capacity_(count) {
        for (size_t i = 0; i < count; ++i) {
            data_[i] = value;
        }
    }

    template <std::input_iterator InputIt>
    Vector(InputIt first, InputIt last) {
        for (; first < last; ++first) {
            PushBack(*first);
        }
    }

    Vector(const Vector &other)
        : data_(std::make_unique<ValueType[]>(other.capacity_)),
          size_(other.size_),
          capacity_(other.capacity_) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Vector(Vector &&other) noexcept
        : data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_) {
        other.size_ = 0;
        other.capacity_ = 0;
        other.data_ = nullptr;
    }

    Vector(std::initializer_list<ValueType> init)
        : data_(std::make_unique<ValueType[]>(init.size())),
          size_(init.size()),
          capacity_(init.size()) {
        size_t i = 0;
        for (const auto &elem : init) {
            data_[i++] = elem;
        }
    };

    // dstrctr
    ~Vector() = default;

    // ops
    Vector &operator=(const Vector &other) {
        if (this == &other) {
            return *this;
        }
        data_.reset();
        data_ = std::make_unique<ValueType[]>(other.capacity_);
        size_ = other.size_;
        capacity_ = other.capacity_;
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
        return *this;
    };

    Vector &operator=(Vector &&other) noexcept {
        if (this == &other) {
            return *this;
        }
        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.size_ = 0;
        other.capacity_ = 0;
        return *this;
    }

    Vector &operator=(std::initializer_list<ValueType> init) {
        data_ = std::make_unique<ValueType[]>(init.size());
        size_ = init.size();
        capacity_ = init.size();
        size_t i = 0;
        for (const auto &elem : init) {
            data_[i++] = elem;
        }
        return *this;
    }

    // assign
    void Assign(size_t count, const T &value) {
        data_ = std::make_unique<ValueType[]>(count);
        size_ = count;
        capacity_ = count;
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = value;
        }
    }

    template <std::input_iterator InputIt>
    void Assign(InputIt first, InputIt last) {
        Clear();
        for (; first < last; ++first) {
            PushBack(*first);
        }
    }

    void Assign(std::initializer_list<ValueType> ilist) {
        data_ = std::make_unique<ValueType[]>(ilist.size());
        size_ = ilist.size();
        capacity_ = ilist.size();
        size_t i = 0;
        for (const auto &elem : ilist) {
            data_[i++] = elem;
        }
    }

    // getters
    Reference At(size_t idx) {
        if (idx >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[idx];
    }

    ConstReference At(size_t idx) const {
        if (idx >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[idx];
    }

    Reference operator[](size_t idx) {
        return data_[idx];
    }

    ConstReference operator[](size_t idx) const {
        return data_[idx];
    }

    Reference Front() {
        return data_[0];
    }

    ConstReference Front() const {
        return data_[0];
    }

    Reference Back() {
        return data_[size_ - 1];
    }

    Reference Back() const {
        return data_[size_ - 1];
    }

    ValueType *Data() {
        return data_.get();
    }

    const ValueType *Data() const {
        return data_.get();
    }

    // iterators
    Iterator Begin() {
        return data_.get();
    }

    Iterator End() {
        return data_.get() + size_;
    }

    ConstIterator Begin() const {
        return data_.get();
    }

    ConstIterator End() const {
        return data_.get() + size_;
    }

    ConstIterator CBegin() const noexcept {
        return data_.get();
    }

    ConstIterator CEnd() const noexcept {
        return data_.get() + size_;
    }

    ReverseIterator RBegin() noexcept {
        return reverse_iterator(End());
    }
    ReverseIterator REnd() noexcept {
        return reverse_iterator(Begin());
    }

    ConstReverseIterator RBegin() const noexcept {
        return const_reverse_iterator(End());
    }
    ConstReverseIterator REnd() const noexcept {
        return const_reverse_iterator(Begin());
    }

    ConstReverseIterator CRBegin() const noexcept {
        return const_reverse_iterator(End());
    }
    ConstReverseIterator CREnd() const noexcept {
        return const_reverse_iterator(Begin());
    }
    // capacity methods
    bool Empty() const {
        return size_ == 0;
    }
    SizeType Size() const {
        return size_;
    }
    SizeType MaxSize() const {
        return std::numeric_limits<size_t>::max() / sizeof(T);
    }
    SizeType Capacity() const {
        return capacity_;
    }
    void Reserve(SizeType new_capacity) {
        if (new_capacity <= capacity_) {
            return;
        }
        std::unique_ptr<ValueType[]> new_data = std::make_unique<ValueType[]>(new_capacity);
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move_if_noexcept(data_[i]);
        }
        capacity_ = new_capacity;
        data_ = std::move(new_data);
    }
    void ShrinkToFit() {
        std::unique_ptr<ValueType[]> new_data = std::make_unique<ValueType[]>(size_);
        capacity_ = size_;
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move_if_noexcept(data_[i]);
        }
        data_ = std::move(new_data);
    }

    // modifiers
    void Clear() {
        size_ = 0;
    }
    Iterator Insert(ConstIterator pos, const T &value) {
        size_t idx = pos - Begin();
        ChangeSizeIfNeeded(1);
        for (size_t i = size_; i-- > idx;) {
            data_[i + 1] = std::move_if_noexcept(data_[i]);
        }
        try {
            data_[idx] = value;
            ++size_;
        } catch (...) {
            for (size_t i = idx; i < size_; ++i) {
                data_[i] = std::move_if_noexcept(data_[i + 1]);
            }
            throw;
        }

        return Begin() + idx;
    }
    Iterator Insert(ConstIterator pos, T &&value) {
        size_t idx = pos - Begin();
        ChangeSizeIfNeeded(1);
        for (size_t i = size_; i-- > idx;) {
            data_[i + 1] = std::move_if_noexcept(data_[i]);
        }
        data_[idx] = std::move(value);
        ++size_;
        return Begin() + idx;
    };
    Iterator Insert(ConstIterator pos, SizeType count, const T &value) {
        size_t idx = pos - Begin();
        ChangeSizeIfNeeded(count);
        for (size_t i = size_; i-- > idx;) {
            data_[i + count] = std::move_if_noexcept(data_[i]);
        }
        for (SizeType i = 0; i < count; ++i) {
            data_[idx + i] = value;
        }
        size_ += count;
        return Begin() + idx;
    }
    template <std::input_iterator InputIt>
    Iterator Insert(ConstIterator pos, InputIt first, InputIt last) {
        size_t idx = pos - Begin();
        for (; first != last; ++first, ++idx) {
            Insert(Begin() + idx, *first);
        }
        return Begin() + idx;
    }
    Iterator Insert(ConstIterator pos, std::initializer_list<ValueType> ilist) {
        size_t idx = pos - Begin();
        size_t count = ilist.size();
        ChangeSizeIfNeeded(count);
        for (size_t i = size_; i-- > idx;) {
            data_[i + count] = std::move_if_noexcept(data_[i]);
        }
        try {
            for (size_t i = 0; i < ilist.size(); ++i) {
                data_[idx + i] = ilist[i];
            }
        } catch (...) {
            for (size_t i = idx; i < size_; ++i) {
                data_[i] = std::move_if_noexcept(data_[i + count]);
            }
            throw;
        }

        size_ += count;
        return Begin() + idx;
    }

    template <class... Args>
    Iterator Emplace(ConstIterator pos, Args &&...args) {
        size_t idx = pos - Begin();

        if (size_ == capacity_) {
            size_t new_capacity = capacity_ * 2;
            if (capacity_ == 0) {
                new_capacity = 1;
            }
            std::unique_ptr<T[]> new_data = std::make_unique<T[]>(new_capacity);

            for (size_t i = 0; i < idx; ++i) {
                new_data[i] = std::move_if_noexcept(data_[i]);
            }

            std::construct_at(new_data.get() + idx, std::forward<Args>(args)...);

            for (size_t i = idx; i < size_; ++i) {
                new_data[i + 1] = std::move_if_noexcept(data_[i]);
            }

            data_ = std::move(new_data);
            capacity_ = new_capacity;
        } else {
            for (size_t i = size_; i-- > idx;) {
                data_[i] = std::move_if_noexcept(data_[i - 1]);
            }
            try {
                std::construct_at(data_.get() + idx, std::forward<Args>(args)...);
            } catch (...) {
                for (size_t i = idx; i < size_; ++i) {
                    data_[i] = std::move_if_noexcept(data_[i + 1]);
                }
                throw;
            }
        }
        ++size_;
        return Begin() + idx;
    }

    Iterator Erase(ConstIterator pos) {
        size_t idx = pos - Begin();
        for (size_t i = idx + 1; i < size_; ++i) {
            data_[i - 1] = std::move_if_noexcept(data_[i]);
        }
        --size_;
        return Begin() + idx;
    }
    Iterator Erase(ConstIterator first, ConstIterator last) {
        size_t idx = first - Begin();
        size_t count = last - first;
        for (size_t i = idx + count; i < size_; ++i) {
            data_[i - count] = std::move_if_noexcept(data_[i]);
        }
        size_ -= count;
        return Begin() + idx;
    }

    void PushBack(const T &value) {
        Insert(End(), value);
    }
    void PushBack(T &&value) {
        Insert(End(), std::move(value));
    }

    template <class... Args>
    ConstReference EmplaceBack(Args &&...args) {
        Emplace(End(), std::forward<Args>(args)...);
        return *(Begin() + size_ - 1);
    }

    void PopBack() {
        data_[size_ - 1]->~T();
        --size_;
    }

    void Resize(SizeType count) {
        if (count < size_) {
            std::unique_ptr<T[]> new_data = std::make_unique<T[]>(count);
            for (size_t i = 0; i < count; ++i) {
                new_data[i] = std::move_if_noexcept(data_[i]);
            }
            data_ = std::move(new_data);
            size_ = count;
            capacity_ = count;
        } else if (count > size_) {
            Reserve(count);
            size_ = count;
        }
    }
    void Resize(SizeType count, const ValueType &value) {
        if (count < size_) {
            std::unique_ptr<T[]> new_data = std::make_unique<T[]>(count);
            for (size_t i = 0; i < count; ++i) {
                new_data[i] = std::move_if_noexcept(data_[i]);
            }
            data_ = std::move(new_data);
            size_ = count;
            capacity_ = count;
        } else if (count > size_) {
            Reserve(count);
            for (size_t i = size_; i < count; ++i) {
                data_[i] = value;
            }
            size_ = count;
        }
    }
    void Swap(Vector &other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

private:
    std::unique_ptr<ValueType[]> data_;
    SizeType size_ = 0;
    SizeType capacity_ = 0;
    void ChangeSizeIfNeeded(size_t count) {
        if (size_ + count > capacity_) {
            size_t new_capacity = std::max(capacity_ * 2, size_ + count);
            if (capacity_ == 0) {
                new_capacity = count;
            }
            Reserve(new_capacity);
        }
    }
};
