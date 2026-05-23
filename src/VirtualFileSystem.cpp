#include "virtual_shell/VirtualFileSystem.hpp"

#include "virtual_shell/Utilities.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

namespace virtual_shell {

VirtualFileSystem::VirtualFileSystem()
    : root_(std::make_shared<FileSystemNode>("", NodeType::Directory)),
      workingDirectory_(root_) {
    seedDemoTree();
}

FileSystemNode::Ptr VirtualFileSystem::root() const {
    return root_;
}

FileSystemNode::Ptr VirtualFileSystem::workingDirectory() const {
    return workingDirectory_;
}

std::string VirtualFileSystem::workingDirectoryPath() const {
    return pathOf(workingDirectory_);
}

bool VirtualFileSystem::changeDirectory(const std::string& path, std::ostream& output) {
    const std::string targetPath = path.empty() ? "/" : path;
    const auto target = resolve(targetPath);

    if (!target) {
        output << "cd: " << targetPath << ": No such file or directory\n";
        return false;
    }

    if (!target->isDirectory()) {
        output << "cd: " << targetPath << ": Not a directory\n";
        return false;
    }

    workingDirectory_ = target;
    return true;
}

void VirtualFileSystem::list(const std::vector<std::string>& paths, std::ostream& output) const {
    const std::vector<std::string> requestedPaths = paths.empty() ? std::vector<std::string>{"."} : paths;
    const bool showHeaders = requestedPaths.size() > 1;

    for (std::size_t index = 0; index < requestedPaths.size(); ++index) {
        const auto& path = requestedPaths[index];
        const auto node = resolve(path);

        if (showHeaders) {
            output << path << ":\n";
        }

        if (!node) {
            output << "ls: cannot access '" << path << "': No such file or directory\n";
        } else if (!node->isDirectory()) {
            printListItem(node, output);
        } else {
            auto children = node->children();
            std::sort(children.begin(), children.end(), [](const auto& left, const auto& right) {
                return left->name() < right->name();
            });

            for (const auto& child : children) {
                printListItem(child, output);
            }
        }

        if (showHeaders && index + 1 < requestedPaths.size()) {
            output << '\n';
        }
    }
}

void VirtualFileSystem::tree(const std::vector<std::string>& paths, std::ostream& output) const {
    const std::vector<std::string> requestedPaths = paths.empty() ? std::vector<std::string>{"."} : paths;
    const bool showHeaders = requestedPaths.size() > 1;

    for (std::size_t index = 0; index < requestedPaths.size(); ++index) {
        const auto& path = requestedPaths[index];
        const auto node = resolve(path);

        if (!node) {
            output << "tree: cannot access '" << path << "': No such file or directory\n";
        } else {
            if (showHeaders) {
                output << path << ":\n";
            }

            output << ".\n";
            if (node->isDirectory()) {
                auto children = node->children();
                std::sort(children.begin(), children.end(), [](const auto& left, const auto& right) {
                    return left->name() < right->name();
                });

                for (std::size_t childIndex = 0; childIndex < children.size(); ++childIndex) {
                    printTree(children[childIndex], "", childIndex + 1 == children.size(), output);
                }
            }
        }

        if (showHeaders && index + 1 < requestedPaths.size()) {
            output << '\n';
        }
    }
}

void VirtualFileSystem::printStats(const std::vector<std::string>& paths, std::ostream& output) const {
    for (const auto& path : paths) {
        const auto node = resolve(path);

        if (!node) {
            output << "stat: cannot stat '" << path << "': No such file or directory\n";
            continue;
        }

        output << "File: " << pathOf(node) << '\n'
               << "Type: " << (node->isDirectory() ? "directory" : "file") << '\n'
               << "Mode: " << node->typeSymbol() << node->permissionString() << '\n'
               << "Created: " << formatTime(node->createdAt()) << '\n'
               << "Modified: " << formatTime(node->modifiedAt()) << '\n';
    }
}

void VirtualFileSystem::find(const std::vector<std::string>& names, std::ostream& output) const {
    for (const auto& name : names) {
        if (name.find('/') != std::string::npos) {
            const auto node = resolve(name);
            if (node) {
                output << pathOf(node) << '\n';
            } else {
                output << "find: '" << name << "': no such file or directory\n";
            }
            continue;
        }

        std::vector<std::string> matches;
        findByName(workingDirectory_, name, matches);

        if (matches.empty()) {
            output << "find: '" << name << "': no such file or directory\n";
        } else {
            std::sort(matches.begin(), matches.end());
            for (const auto& match : matches) {
                output << match << '\n';
            }
        }
    }
}

bool VirtualFileSystem::makeDirectory(const std::string& path, std::ostream& output) {
    const auto parentAndName = resolveParent(path, output, "mkdir");
    if (!parentAndName) {
        return false;
    }

    if (findChild(parentAndName->parent, parentAndName->name)) {
        output << "mkdir: cannot create directory '" << path << "': File exists\n";
        return false;
    }

    createNode(parentAndName->parent, parentAndName->name, NodeType::Directory);
    output << "mkdir: created directory '" << path << "'\n";
    return true;
}

bool VirtualFileSystem::makeFile(const std::string& path, std::ostream& output) {
    const auto parentAndName = resolveParent(path, output, "touch");
    if (!parentAndName) {
        return false;
    }

    const auto existing = findChild(parentAndName->parent, parentAndName->name);
    if (existing) {
        existing->touch();
        output << "touch: updated timestamp for '" << path << "'\n";
        return true;
    }

    createNode(parentAndName->parent, parentAndName->name, NodeType::File);
    output << "touch: created file '" << path << "'\n";
    return true;
}

bool VirtualFileSystem::remove(const std::string& path, bool recursive, bool directoryOnly, std::ostream& output) {
    const std::string command = directoryOnly ? "rmdir" : "rm";
    const auto parentAndName = resolveParent(path, output, command);
    if (!parentAndName) {
        return false;
    }

    const auto target = findChild(parentAndName->parent, parentAndName->name);
    if (!target) {
        output << command << ": cannot remove '" << path << "': No such file or directory\n";
        return false;
    }

    if (directoryOnly && !target->isDirectory()) {
        output << "rmdir: failed to remove '" << path << "': Not a directory\n";
        return false;
    }

    if (target->isDirectory()) {
        if (directoryOnly && !target->children().empty()) {
            output << "rmdir: failed to remove '" << path << "': Directory not empty\n";
            return false;
        }

        if (!directoryOnly && !recursive) {
            output << "rm: cannot remove '" << path << "': Is a directory (use rm -r)\n";
            return false;
        }
    }

    detachChild(parentAndName->parent, target);
    parentAndName->parent->touch();
    output << command << ": removed '" << path << "'\n";
    return true;
}

bool VirtualFileSystem::copy(const std::string& sourcePath, const std::string& destinationPath, std::ostream& output) {
    const auto source = resolve(sourcePath);
    if (!source) {
        output << "cp: cannot stat '" << sourcePath << "': No such file or directory\n";
        return false;
    }

    if (source == root_) {
        output << "cp: refusing to copy root directory\n";
        return false;
    }

    FileSystemNode::Ptr targetParent;
    std::string targetName;
    const auto destination = resolve(destinationPath);

    if (destination && destination->isDirectory()) {
        targetParent = destination;
        targetName = source->name();
    } else {
        const auto parentAndName = resolveParent(destinationPath, output, "cp");
        if (!parentAndName) {
            return false;
        }

        targetParent = parentAndName->parent;
        targetName = parentAndName->name;
    }

    if (source->isDirectory() && isAncestorOf(source, targetParent)) {
        output << "cp: cannot copy a directory into itself\n";
        return false;
    }

    if (findChild(targetParent, targetName)) {
        output << "cp: cannot create '" << destinationPath << "': File exists\n";
        return false;
    }

    targetParent->children().push_back(cloneSubtree(source, targetParent, targetName));
    sortChildren(targetParent);
    targetParent->touch();
    output << "cp: copied '" << sourcePath << "' to '" << destinationPath << "'\n";
    return true;
}

bool VirtualFileSystem::move(const std::string& sourcePath, const std::string& destinationPath, std::ostream& output) {
    const auto source = resolve(sourcePath);
    if (!source) {
        output << "mv: cannot stat '" << sourcePath << "': No such file or directory\n";
        return false;
    }

    if (source == root_) {
        output << "mv: refusing to move root directory\n";
        return false;
    }

    FileSystemNode::Ptr targetParent;
    std::string targetName;
    const auto destination = resolve(destinationPath);

    if (destination && destination->isDirectory()) {
        targetParent = destination;
        targetName = source->name();
    } else {
        const auto parentAndName = resolveParent(destinationPath, output, "mv");
        if (!parentAndName) {
            return false;
        }

        targetParent = parentAndName->parent;
        targetName = parentAndName->name;
    }

    if (source->isDirectory() && isAncestorOf(source, targetParent)) {
        output << "mv: cannot move a directory into itself\n";
        return false;
    }

    const auto existing = findChild(targetParent, targetName);
    if (existing && existing != source) {
        output << "mv: cannot move to '" << destinationPath << "': File exists\n";
        return false;
    }

    const auto oldParent = source->parent();
    if (!oldParent) {
        output << "mv: cannot move '" << sourcePath << "'\n";
        return false;
    }

    if (oldParent == targetParent && source->name() == targetName) {
        output << "mv: '" << sourcePath << "' and '" << destinationPath << "' are the same file\n";
        return true;
    }

    detachChild(oldParent, source);
    source->setParent(targetParent);
    source->rename(targetName);
    targetParent->children().push_back(source);
    sortChildren(targetParent);
    oldParent->touch();
    targetParent->touch();
    output << "mv: moved '" << sourcePath << "' to '" << destinationPath << "'\n";
    return true;
}

bool VirtualFileSystem::edit(const std::string& path, const std::vector<std::string>& lines, std::ostream& output) {
    const auto node = resolve(path);
    if (!node) {
        output << "edit: cannot open '" << path << "': No such file or directory\n";
        return false;
    }

    if (node->isDirectory()) {
        output << "edit: cannot edit '" << path << "': Is a directory\n";
        return false;
    }

    node->contents() = lines;
    node->touch();
    output << "edit: updated contents of '" << path << "'\n";
    return true;
}

bool VirtualFileSystem::cat(const std::string& path, std::ostream& output) const {
    const auto node = resolve(path);
    if (!node) {
        output << "cat: " << path << ": No such file or directory\n";
        return false;
    }

    if (node->isDirectory()) {
        output << "cat: " << path << ": Is a directory\n";
        return false;
    }

    for (const auto& line : node->contents()) {
        output << line << '\n';
    }

    return true;
}

bool VirtualFileSystem::chmod(const std::string& mode, const std::string& path, std::ostream& output) {
    if (mode.size() != 1 || mode[0] < '0' || mode[0] > '7') {
        output << "chmod: invalid mode: " << mode << '\n';
        return false;
    }

    const auto node = resolve(path);
    if (!node) {
        output << "chmod: cannot access '" << path << "': No such file or directory\n";
        return false;
    }

    node->setPermission(mode[0] - '0');
    output << "chmod: updated permissions of '" << path << "'\n";
    return true;
}

void VirtualFileSystem::seedDemoTree() {
    const auto home = createNode(root_, "home", NodeType::Directory);
    const auto user = createNode(home, "user", NodeType::Directory);
    const auto documents = createNode(user, "documents", NodeType::Directory);
    createNode(documents, "file1.txt", NodeType::File);
    createNode(documents, "file2.txt", NodeType::File);

    const auto pictures = createNode(user, "pictures", NodeType::Directory);
    createNode(pictures, "image1.jpg", NodeType::File);
    createNode(pictures, "image2.png", NodeType::File);
}

FileSystemNode::Ptr VirtualFileSystem::createNode(FileSystemNode::Ptr parent, const std::string& name, NodeType type) {
    auto node = std::make_shared<FileSystemNode>(name, type, parent);
    parent->children().push_back(node);
    sortChildren(parent);
    parent->touch();
    return node;
}

FileSystemNode::Ptr VirtualFileSystem::resolve(const std::string& path) const {
    if (path.empty() || path == ".") {
        return workingDirectory_;
    }

    auto current = path.front() == '/' ? root_ : workingDirectory_;
    const auto parts = splitPath(path);

    for (const auto& part : parts) {
        if (part == ".") {
            continue;
        }

        if (part == "..") {
            const auto parent = current->parent();
            if (parent) {
                current = parent;
            }
            continue;
        }

        if (!current->isDirectory()) {
            return nullptr;
        }

        current = findChild(current, part);
        if (!current) {
            return nullptr;
        }
    }

    return current;
}

std::optional<VirtualFileSystem::ParentAndName> VirtualFileSystem::resolveParent(
    const std::string& path,
    std::ostream& output,
    const std::string& command) const {
    std::string normalized = trim(path);
    while (normalized.size() > 1 && normalized.back() == '/') {
        normalized.pop_back();
    }

    if (normalized.empty() || normalized == "/") {
        output << command << ": invalid path '" << path << "'\n";
        return std::nullopt;
    }

    const auto slash = normalized.find_last_of('/');
    const std::string name = slash == std::string::npos ? normalized : normalized.substr(slash + 1);
    const std::string parentPath = slash == std::string::npos
                                       ? "."
                                       : (slash == 0 ? "/" : normalized.substr(0, slash));

    if (name.empty() || name == "." || name == "..") {
        output << command << ": invalid name '" << name << "'\n";
        return std::nullopt;
    }

    const auto parent = resolve(parentPath);
    if (!parent) {
        output << command << ": cannot access '" << parentPath << "': No such file or directory\n";
        return std::nullopt;
    }

    if (!parent->isDirectory()) {
        output << command << ": cannot access '" << parentPath << "': Not a directory\n";
        return std::nullopt;
    }

    return ParentAndName{parent, name};
}

FileSystemNode::Ptr VirtualFileSystem::findChild(FileSystemNode::Ptr parent, const std::string& name) const {
    if (!parent || !parent->isDirectory()) {
        return nullptr;
    }

    const auto& children = parent->children();
    const auto match = std::find_if(children.begin(), children.end(), [&](const auto& child) {
        return child->name() == name;
    });

    return match == children.end() ? nullptr : *match;
}

std::vector<std::string> VirtualFileSystem::splitPath(const std::string& path) const {
    std::vector<std::string> parts;
    std::stringstream stream(path);
    std::string part;

    while (std::getline(stream, part, '/')) {
        if (!part.empty()) {
            parts.push_back(part);
        }
    }

    return parts;
}

std::string VirtualFileSystem::pathOf(FileSystemNode::Ptr node) const {
    if (!node || node == root_) {
        return "/";
    }

    std::vector<std::string> parts;
    while (node && node != root_) {
        parts.push_back(node->name());
        node = node->parent();
    }

    std::reverse(parts.begin(), parts.end());

    std::string path;
    for (const auto& part : parts) {
        path += "/" + part;
    }

    return path.empty() ? "/" : path;
}

void VirtualFileSystem::printListItem(FileSystemNode::Ptr node, std::ostream& output) const {
    output << node->typeSymbol() << node->permissionString() << '\t'
           << formatTime(node->modifiedAt()) << '\t'
           << node->name() << '\n';
}

void VirtualFileSystem::printTree(FileSystemNode::Ptr node, const std::string& prefix, bool isLast, std::ostream& output) const {
    output << prefix << (isLast ? "`-- " : "|-- ") << node->name() << '\n';

    if (!node->isDirectory()) {
        return;
    }

    auto children = node->children();
    std::sort(children.begin(), children.end(), [](const auto& left, const auto& right) {
        return left->name() < right->name();
    });

    const std::string nextPrefix = prefix + (isLast ? "    " : "|   ");
    for (std::size_t index = 0; index < children.size(); ++index) {
        printTree(children[index], nextPrefix, index + 1 == children.size(), output);
    }
}

void VirtualFileSystem::findByName(FileSystemNode::Ptr node, const std::string& name, std::vector<std::string>& matches) const {
    if (!node) {
        return;
    }

    if (node->name() == name) {
        matches.push_back(pathOf(node));
    }

    if (!node->isDirectory()) {
        return;
    }

    for (const auto& child : node->children()) {
        findByName(child, name, matches);
    }
}

FileSystemNode::Ptr VirtualFileSystem::cloneSubtree(FileSystemNode::Ptr source, FileSystemNode::Ptr parent, const std::string& name) const {
    auto clone = std::make_shared<FileSystemNode>(name, source->type(), parent);
    clone->setPermission(source->permission());
    clone->contents() = source->contents();

    if (source->isDirectory()) {
        for (const auto& child : source->children()) {
            clone->children().push_back(cloneSubtree(child, clone, child->name()));
        }
        sortChildren(clone);
    }

    return clone;
}

bool VirtualFileSystem::isAncestorOf(FileSystemNode::Ptr ancestor, FileSystemNode::Ptr node) const {
    while (node) {
        if (node == ancestor) {
            return true;
        }

        node = node->parent();
    }

    return false;
}

bool VirtualFileSystem::detachChild(FileSystemNode::Ptr parent, FileSystemNode::Ptr child) {
    auto& children = parent->children();
    const auto originalSize = children.size();

    children.erase(std::remove(children.begin(), children.end(), child), children.end());
    return children.size() != originalSize;
}

void VirtualFileSystem::sortChildren(FileSystemNode::Ptr parent) const {
    auto& children = parent->children();
    std::sort(children.begin(), children.end(), [](const auto& left, const auto& right) {
        return left->name() < right->name();
    });
}

} // namespace virtual_shell
