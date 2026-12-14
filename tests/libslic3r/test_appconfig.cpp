#include <catch2/catch_all.hpp>

#include "libslic3r/AppConfig.hpp"

using namespace Slic3r;

TEST_CASE("AppConfig network version helpers", "[AppConfig]") {
    AppConfig config;

    SECTION("skipped versions starts empty") {
        auto skipped = config.get_skipped_network_versions();
        REQUIRE(skipped.empty());
    }

    SECTION("add and check skipped version") {
        config.add_skipped_network_version("02.01.01.52");
        REQUIRE(config.is_network_version_skipped("02.01.01.52"));
        REQUIRE_FALSE(config.is_network_version_skipped("02.03.00.62"));
    }

    SECTION("multiple skipped versions") {
        config.add_skipped_network_version("02.01.01.52");
        config.add_skipped_network_version("02.00.02.50");

        auto skipped = config.get_skipped_network_versions();
        REQUIRE(skipped.size() == 2);
        REQUIRE(config.is_network_version_skipped("02.01.01.52"));
        REQUIRE(config.is_network_version_skipped("02.00.02.50"));
    }

    SECTION("clear skipped versions") {
        config.add_skipped_network_version("02.01.01.52");
        config.clear_skipped_network_versions();
        REQUIRE_FALSE(config.is_network_version_skipped("02.01.01.52"));
    }

    SECTION("duplicate add is idempotent") {
        config.add_skipped_network_version("02.01.01.52");
        config.add_skipped_network_version("02.01.01.52");

        auto skipped = config.get_skipped_network_versions();
        REQUIRE(skipped.size() == 1);
        REQUIRE(config.is_network_version_skipped("02.01.01.52"));
    }
}

TEST_CASE("AppConfig ai_slicer section round-trip", "[AppConfig]") {
    AppConfig config;

    SECTION("defaults are empty strings") {
        auto cfg = config.get_ai_config();
        REQUIRE(cfg.provider.empty());
        REQUIRE(cfg.gateway_url.empty());
        REQUIRE(cfg.api_key.empty());
        REQUIRE(cfg.model.empty());
    }

    SECTION("set and get round-trips all fields") {
        AIProviderConfig input;
        input.provider    = "openai";
        input.gateway_url = "https://api.openai.com/v1";
        input.api_key     = "sk-test-1234";
        input.model       = "gpt-4o";

        config.set_ai_config(input);
        auto output = config.get_ai_config();

        REQUIRE(output.provider    == input.provider);
        REQUIRE(output.gateway_url == input.gateway_url);
        REQUIRE(output.api_key     == input.api_key);
        REQUIRE(output.model       == input.model);
        REQUIRE(output == input);
    }

    SECTION("overwrite updates all fields") {
        AIProviderConfig first;
        first.provider    = "openai";
        first.gateway_url = "https://api.openai.com/v1";
        first.api_key     = "sk-first";
        first.model       = "gpt-4o";
        config.set_ai_config(first);

        AIProviderConfig second;
        second.provider    = "ollama";
        second.gateway_url = "http://localhost:11434";
        second.api_key     = "";
        second.model       = "llama3";
        config.set_ai_config(second);

        auto output = config.get_ai_config();
        REQUIRE(output.provider    == "ollama");
        REQUIRE(output.gateway_url == "http://localhost:11434");
        REQUIRE(output.api_key.empty());
        REQUIRE(output.model       == "llama3");
        REQUIRE(output != first);
    }
}
