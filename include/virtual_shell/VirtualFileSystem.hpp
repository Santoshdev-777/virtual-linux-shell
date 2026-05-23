#pragma once

#include "virtual_shell/FileSystemNode.hpp"

#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

namespace virtual_shell {

class VirtualFileSystem {
public:
    VirtualFileSystem();

    FileSystemNode::Ptr root() const;
    FileSystemNode::Ptr workingDirectory() const;
    std::string workingDirectoryPath() const;

    bool changeDirectory(const std::string& path, std::ostream& output);
    void list(const std::vector<std::string>& paths, std::ostream& output) const;
    void tree(const std::vector<std::string>& paths, std::ostream& output) const;
    void printStats(const std::vector<std::string>& paths, std::ostream& output) const;
    void find(const std::vector<std::string>& names, std::ostream& output) const;

    bool makeDirectory(const std::string& path, std::ostream& output);
    bool makeFile(const std::string& path, std::ostream& output);
    bool remove(const std::string& path, bool recursive, bool directoryOnly, std::ostream& output);
    bool copy(const std::string& sourcePath, const std::string& destinationPath, std::ostream& output);
    bool move(const std::string& sourcePath, const std::string& destinationPath, std::ostream& output);
    bool edit(const std::string& path, const std::vector<std::string>& lines, std::ostream& output);
    bool cat(const std::string& path, std::ostream& output) const;
    bool chmod(const std::string& mode, const std::string& path, std::ostream& output);

private:
    struct ParentAndName {
        FileSystemNode::Ptr parent;
        std::string name;
    };

    FileSystemNode::Ptr root_;
    FileSystemNode::Ptr workingDirectory_;

    void seedDemoTree();
    FileSystemNode::Ptr createNode(FileSystemNode::Ptr parent, const std::string& name, NodeType type);

    FileSystemNode::Ptr resolve(const std::string& path) const;
    std::optional<ParentAndName> resolveParent(const std::string& path, std::ostream& output, const std::string& command) const;
    FileSystemNode::Ptr findChild(FileSystemNode::Ptr parent, const std::string& name) const;
    std::vector<std::string> splitPath(const std::string& path) const;

    std::string pathOf(FileSystemNode::Ptr node) const;
    void printListItem(FileSystemNode::Ptr node, std::ostream& output) const;
    void printTree(FileSystemNode::Ptr node, const std::string& prefix, bool isLast, std::ostream& output) const;
    void findByName(FileSystemNode::Ptr node, const std::string& name, std::vector<std::string>& matches) const;

    FileSystemNode::Ptr cloneSubtree(FileSystemNode::Ptr source, FileSystemNode::Ptr parent, const std::string& name) const;
    bool isAncestorOf(FileSystemNode::Ptr ancestor, FileSystemNode::Ptr node) const;
    bool detachChild(FileSystemNode::Ptr parent, FileSystemNode::Ptr child);
    void sortChildren(FileSystemNode::Ptr parent) const;
};

} // namespace virtual_shell
