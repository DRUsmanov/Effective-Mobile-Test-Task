#pragma once

#include "list_node.h"

#include <string_view>
#include <unordered_map>

class ListNodeSerializer {
public:
    using SerializeListNodeMap = std::unordered_map<const ListNode*, size_t>;

    void SerializeInFile(const ListNode* head, std::string_view file_name) const;
};