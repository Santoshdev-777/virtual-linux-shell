#include "virtual_shell/FileSystemNode.hpp"

#include <array>
#include <utility>

namespace virtual_shell {

FileSystemNode::FileSystemNode(std::string nodeName, NodeType nodeType, WeakPtr nodeParent)
    : name_(std::move(nodeName)),
      type_(nodeType),
      permission_(6),
      createdAt_(std::time(nullptr)),
      modifiedAt_(createdAt_),
      parent_(std::move(nodeParent)) {}

const std::string& FileSystemNode::name() const {
    return name_;
}

void FileSystemNode::rename(std::string nextName) {
    name_ = std::move(nextName);
    touch();
}

NodeType FileSystemNode::type() const {
    return type_;
}

bool FileSystemNode::isDirectory() const {
    return type_ == NodeType::Directory;
}

char FileSystemNode::typeSymbol() const {
    return isDirectory() ? 'd' : '-';
}

int FileSystemNode::permission() const {
    return permission_;
}

void FileSystemNode::setPermission(int nextPermission) {
    permission_ = nextPermission;
    touch();
}

std::string FileSystemNode::permissionString() const {
    static const std::array<const char*, 8> permissions = {
        "---", "--x", "-w-", "-wx", "r--", "r-x", "rw-", "rwx",
    };

    if (permission_ < 0 || permission_ >= static_cast<int>(permissions.size())) {
        return "---";
    }

    return permissions[permission_];
}

std::time_t FileSystemNode::createdAt() const {
    return createdAt_;
}

std::time_t FileSystemNode::modifiedAt() const {
    return modifiedAt_;
}

void FileSystemNode::touch() {
    modifiedAt_ = std::time(nullptr);
}

FileSystemNode::Ptr FileSystemNode::parent() const {
    return parent_.lock();
}

void FileSystemNode::setParent(WeakPtr nextParent) {
    parent_ = std::move(nextParent);
    touch();
}

std::vector<FileSystemNode::Ptr>& FileSystemNode::children() {
    return children_;
}

const std::vector<FileSystemNode::Ptr>& FileSystemNode::children() const {
    return children_;
}

std::vector<std::string>& FileSystemNode::contents() {
    return contents_;
}

const std::vector<std::string>& FileSystemNode::contents() const {
    return contents_;
}

} // namespace virtual_shell
