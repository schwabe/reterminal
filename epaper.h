bool parse_tonne(const std::string &event, char *str, int strlen)
{
    time_t currTime = id(homeassistant_time).now().timestamp;

    struct tm nexttime {};
    strptime(event.c_str(), "%Y-%m-%d", &nexttime);

    time_t upcoming_time = mktime(&nexttime);

    auto delta = upcoming_time - currTime;

    strftime(str, strlen, "%A %d.%m", &nexttime);

    return (delta < 3 * 24 * 3600);
}

const char* get_weather_icon(const std::string &condition, const char *fallback = "\U000F02D6")
{
    std::map<std::string, const char*> weather_icon_map
        {
        {"cloudy", "\U000F0590"},
        {"cloudy-alert", "\U000F0F2F"},
        {"cloudy-arrow-right", "\U000F0E6E"},
        {"clear-night", "\U000F0594"},
        {"fog", "\U000F0591"},
        {"hail", "\U000F0592"},
        {"hazy", "\U000F0F30"},
        {"hurricane", "\U000F0898"},
        {"lightning", "\U000F0593"},
        {"lightning-rainy", "\U000F067E"},
        {"night", "\U000F0594"},
        {"night-partly-cloudy", "\U000F0F31"},
        {"partlycloudy", "\U000F0595"},
        {"partly cloudy", "\U000F0595"},
        {"partly-lightning", "\U000F0F32"},
        {"partly-rainy", "\U000F0F33"},
        {"partly-snowy", "\U000F0F34"},
        {"partly-snowy-rainy", "\U000F0F35"},
        {"pouring", "\U000F0596"},
        {"rainy", "\U000F0597"},
        {"snowy", "\U000F0598"},
        {"snowy-heavy", "\U000F0F36"},
        {"snowy-rainy", "\U000F067F"},
        {"sunny", "\U000F0599"},
        {"sunny-alert", "\U000F0F37"},
        {"sunny-off", "\U000F14E4"},
        {"sunset", "\U000F059A"},
        {"sunset-down", "\U000F059B"},
        {"sunset-up", "\U000F059C"},
        {"tornado", "\U000F0F38"},
        {"windy", "\U000F059D"},
        {"windy-variant", "\U000F059E"},
        };

    const char *weather_icon = fallback;
    if (weather_icon_map.find(condition) != weather_icon_map.end())
    {
        weather_icon = weather_icon_map[condition];
    }
    return weather_icon;
}