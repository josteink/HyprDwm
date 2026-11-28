#include <config/lua/types/LuaConfigColor.hpp>

#include <gtest/gtest.h>

extern "C" {
#include <lualib.h>
#include <lauxlib.h>
}

using namespace Config;
using namespace Config::Lua;

namespace {
    class CLuaState {
      public:
        CLuaState() : m_lua(luaL_newstate()) {
            luaL_openlibs(m_lua);
        }

        ~CLuaState() {
            if (m_lua)
                lua_close(m_lua);
        }

        lua_State* get() const {
            return m_lua;
        }

      private:
        lua_State* m_lua = nullptr;
    };
}

// Fork-specific coverage for numeric and -1 colors in the Lua config parser.
// Kept in its own file so upstream changes to ConfigValueTypes.cpp do not conflict.
TEST(ConfigLuaValueTypes, colorAcceptsNumericForms) {
    CLuaState       S;
    const auto      L = S.get();

    CLuaConfigColor value(0);

    lua_pushinteger(L, 0xFF00FF00);
    auto err = value.parse(L);
    lua_pop(L, 1);
    EXPECT_EQ(err.errorCode, PARSE_ERROR_OK);
    EXPECT_EQ(value.parsed(), 0xFF00FF00);

    lua_pushinteger(L, -1);
    err = value.parse(L);
    lua_pop(L, 1);
    EXPECT_EQ(err.errorCode, PARSE_ERROR_OK);
    EXPECT_EQ(value.parsed(), -1);

    lua_pushstring(L, "-1");
    err = value.parse(L);
    lua_pop(L, 1);
    EXPECT_EQ(err.errorCode, PARSE_ERROR_OK);
    EXPECT_EQ(value.parsed(), -1);

    lua_pushnumber(L, 0x100000000);
    err = value.parse(L);
    lua_pop(L, 1);
    EXPECT_EQ(err.errorCode, PARSE_ERROR_BAD_VALUE);
}
