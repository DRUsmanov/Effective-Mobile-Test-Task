#include "deserializer.h"

#include <fstream>

std::pair<ListNode*, int> ListNodeDeserializer::PaseFromStr(std::string_view node_as_str) const {
    size_t semicolon_pos = node_as_str.find(';');
    std::string data = std::string(node_as_str.substr(0, semicolon_pos));
    int rand_pos = std::stoi(std::string(node_as_str.substr(semicolon_pos + 1)));

    ListNode* list_node = new ListNode;
    list_node->data = data;
    return {list_node, rand_pos};
}

void ListNodeDeserializer::SetListNodeRandPtr(const DeserializeListNodeMap& list_nodes_map) const {
    for (const auto& [pos, list_node_pair] : list_nodes_map) {
        int list_node_rand_index = list_node_pair.second;
        if (list_node_rand_index > 0){
            list_node_pair.first->rand = list_nodes_map.at(list_node_rand_index).first;
        }
    }
}

ListNode* ListNodeDeserializer::DeserializeFromFile(std::string_view file_name) const {
    auto file = std::ifstream(std::string(file_name));
    std::string node_as_str;
    DeserializeListNodeMap list_nodes_map;
    ListNode* head = nullptr;
    ListNode* prev = nullptr;
    size_t pos_counter = 1;

    while (getline(file, node_as_str)){
        auto [list_node, rand_pos] = PaseFromStr(node_as_str);
        if (!head) {
            head = list_node;
            prev = list_node;
        }
        else {
            prev->next = list_node;
            list_node->prev = prev;
            prev = list_node;
        }
        list_nodes_map[pos_counter++] = {list_node, rand_pos};
    }
    SetListNodeRandPtr(list_nodes_map);
    return head;
}