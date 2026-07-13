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
        AIProviderConfig cfg = config.get_ai_config();
        REQUIRE(cfg.provider.empty());
        REQUIRE(cfg.gateway_url.empty());
        REQUIRE(cfg.api_key.empty());
        REQUIRE(cfg.model.empty());
    }

    SECTION("set and get all fields") {
        AIProviderConfig in;
        in.provider    = "openai";
        in.gateway_url = "https://api.openai.com/v1";
        in.api_key     = "sk-test-key";
        in.model       = "gpt-4o";
        config.set_ai_config(in);

        AIProviderConfig out = config.get_ai_config();
        REQUIRE(out.provider    == "openai");
        REQUIRE(out.gateway_url == "https://api.openai.com/v1");
        REQUIRE(out.api_key     == "sk-test-key");
        REQUIRE(out.model       == "gpt-4o");
    }

    SECTION("overwrite existing values") {
        AIProviderConfig first;
        first.provider = "ollama";
        first.model    = "llama3";
        config.set_ai_config(first);

        AIProviderConfig second;
        second.provider = "openai";
        second.model    = "gpt-4o-mini";
        config.set_ai_config(second);

        AIProviderConfig out = config.get_ai_config();
        REQUIRE(out.provider == "openai");
        REQUIRE(out.model    == "gpt-4o-mini");
    }
}
