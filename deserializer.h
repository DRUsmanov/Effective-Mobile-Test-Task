#pragma once

#include "list_node.h"

#include <string_view>
#include <unordered_map>

class ListNodeDeserializer {
public:
    using DeserializeListNodeMap = std::unordered_map<size_t, std::pair<ListNode*, int>>;

    ListNode* DeserializeFromFile(std::string_view file_name) const;

private:
    std::pair<ListNode*, int> PaseFromStr(std::string_view node_as_str) const;
    void SetListNodeRandPtr(const DeserializeListNodeMap& list_nodes_pair_map) const;

};