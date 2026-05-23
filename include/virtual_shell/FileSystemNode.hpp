#pragma once

#include <ctime>
#include <memory>
#include <string>
#include <vector>

namespace virtual_shell {

enum class NodeType {
    Directory,
    File,
};

class FileSystemNode {
public:
    using Ptr = std::shared_ptr<FileSystemNode>;
    using WeakPtr = std::weak_ptr<FileSystemNode>;

    FileSystemNode(std::string nodeName, NodeType nodeType, WeakPtr nodeParent = {});

    const std::string& name() const;
    void rename(std::string nextName);

    NodeType type() const;
    bool isDirectory() const;
    char typeSymbol() const;

    int permission() const;
    void setPermission(int nextPermission);
    std::string permissionString() const;

    std::time_t createdAt() const;
    std::time_t modifiedAt() const;
    void touch();

    Ptr parent() const;
    void setParent(WeakPtr nextParent);

    std::vector<Ptr>& children();
    const std::vector<Ptr>& children() const;

    std::vector<std::string>& contents();
    const std::vector<std::string>& contents() const;

private:
    std::string name_;
    NodeType type_;
    int permission_;
    std::time_t createdAt_;
    std::time_t modifiedAt_;
    WeakPtr parent_;
    std::vector<Ptr> children_;
    std::vector<std::string> contents_;
};

} // namespace virtual_shell
