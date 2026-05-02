#include "serializer.h"

#include <fstream>
#include <sstream>
#include <vector>

void ListNodeSerializer::SerializeInFile(const ListNode* head, std::string_view file_name) const {
    auto file = std::ofstream(std::string(file_name));
    SerializeListNodeMap list_node_map;
    std::vector<const ListNode*> list_node_vector;
    const ListNode* current = head;
    size_t pos_counter = 1;
    std::string serelized_list;
    

    while (current){
        list_node_vector.push_back(current);
        list_node_map[current] = pos_counter++;
        current = current->next;
    }

    bool is_first = true;

    for (const auto& node : list_node_vector) {
        const ListNode* rand = node->rand;
        std::stringstream s;
        std::string rand_pos = "-1";
        if (rand){
            s << list_node_map.at(rand);
            s >> rand_pos;
        }
        if (!is_first){
            serelized_list.append("\n");
        }
        serelized_list.append(node->data).append(";").append(rand_pos);
        is_first = false;
    }

    file << serelized_list;
}
