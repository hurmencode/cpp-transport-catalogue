#pragma once

#include "json.h"
#include "json_builder.h"
#include "map_renderer.h"
#include "transport_catalogue.h"
#include "transport_router.h"
#include "request_handler.h"

#include <vector>

class JsonReader {
public:
    /**
     * Парсит входящий поток и заполняет массивы base_requests_
     */
    void ParseStream(std::istream &ist);

    /**
     * Наполняет транспортный справочник данными, используя запросы из base_requests_
     */
    void FillCatalogue(catalogue::TransportCatalogue &catalogue) const;

    /**
     * Наполняет визуализатор карты данными, используя запросы из base_requests_
     */
    const renderer::Params &FillRenderSettings() const;

    /**
     * Наполняет визуализатор карты данными, используя запросы из base_requests_
     */
    const router::Params &FillRouterSettings() const;

    /**
     * Выводит данные в поток.
     * В качестве аргументов требует RequestHandler, являющийся оболочкой между системами "Каталог" и "Рендер"
     */
    void ParseRequests(const RequestHandler& handler, std::ostream &out) const;

private:
    std::vector<std::string_view> ParseRoute(const json::Dict &requests);
    std::pair<const geo::Coordinates, std::map<std::string_view, int>> ParseStop(const json::Dict &requests);
    void ParseBaseRequests(const json::Array &requests);
    void ParseStatRequests(const json::Array &requests);
    void ParseRenderSettings(const json::Dict &requests);
    void ParseRouterSettings(const json::Dict &requests);

    json::Node node_ = nullptr;

    std::vector<BaseRequestDescription> base_requests_;
    std::vector<StatRequestDescription> stat_requests_;
    renderer::Params render_settings_;
    router::Params router_settings_;
};