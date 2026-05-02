#include "deserializer.h"
#include "serializer.h"

#include <string_view>

/**
 * Доступ к входному файлу осуществляется либо по полному пути к нему, либо по имени, при этом файл должен находится рядом с исполняемым
 * 
 * Из-за отсутствия требования по обработке невалидных даных, по-умолчанию считаю что все данные валидны, а именно:
 * 1. В каждой строке после ; содержится строка, которую можно преобразовать в число, например 123 или 123abc (abc будет отброшено)
 * 2. Все полученные после ; числа либо меньше нуля, либо не превышают (количество нод - 1)
*/

using namespace std::literals;

constexpr std::string_view input_file = "inlet.in"sv;
constexpr std::string_view output_file = "outlet.out"sv;

int main() {
    auto list_node_deserializer = ListNodeDeserializer{};
    auto list_node_serializer = ListNodeSerializer{};

    ListNode* list = list_node_deserializer.DeserializeFromFile(input_file);
    list_node_serializer.SerializeInFile(list, output_file);
    return 0;
}