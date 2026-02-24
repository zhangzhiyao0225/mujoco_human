#pragma once
#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include <pugixml.hpp>

#include <vector>
#include <map>
#include <unordered_map>
#include <optional>

namespace bitbot
{

    class ConfigParser
    {
    public:
        ConfigParser();

        void ParseFile(const std::string &file);
        void ParseData(const std::string &data);

        const pugi::xml_node GetBitbotNode() const;
        const pugi::xml_node GetBusNode() const;

        static void ParseAttribute2b(bool &val, const pugi::xml_attribute &attr);
        static void ParseAttribute2s(std::string &val, const pugi::xml_attribute &attr);        // 将节点属性解析到string类型
        static void ParseAttribute2ui(unsigned int &val, const pugi::xml_attribute &attr);      // 将节点属性解析到uint类型
        static void ParseAttribute2i(int &val, const pugi::xml_attribute &attr);                // 将节点属性解析到int类型
        static void ParseAttribute2i(std::optional<int> &val, const pugi::xml_attribute &attr); // 将节点属性解析到int类型
        static void ParseAttribute2d(double &val, const pugi::xml_attribute &attr);             // 将节点属性解析到double类型

        static void ParseNodeText2b(bool &val, const pugi::xml_node &node);
        static void ParseNodeText2s(std::string &val, const pugi::xml_node &node);   // 将节点文本解析到string类型
        static void ParseNodeText2ui(unsigned int &val, const pugi::xml_node &node); // 将节点文本解析到uint类型
        static void ParseNodeText2i(int &val, const pugi::xml_node &node);           // 将节点文本解析到int类型
        static void ParseNodeText2d(double &val, const pugi::xml_node &node);        // 将节点文本解析到double类型

    private:
        /**
         * @brief 解析所有设备
         *
         */
        // void ParseDevices();
        // void ParseMotors();
        // void ParseIMUs();
        // void ParseForceSensors();

        pugi::xml_document doc_;
    };

}

#endif // CONFIG_PARSER_H
