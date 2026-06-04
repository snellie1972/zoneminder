/*
 * This file is part of the ZoneMinder Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "zm_catch2.h"

#include "zm_mem_utils.h"

TEST_CASE("mempbrk: basic search") {
  const char *buf = "hello world";

  SECTION("find first matching byte") {
    char *result = mempbrk(buf, "o", 11);
    REQUIRE(result != nullptr);
    REQUIRE(*result == 'o');
    REQUIRE(result == buf + 4);
  }

  SECTION("find among multiple accept chars") {
    char *result = mempbrk(buf, "wo", 11);
    REQUIRE(result != nullptr);
    REQUIRE(*result == 'o');
    REQUIRE(result == buf + 4);
  }

  SECTION("no match") {
    char *result = mempbrk(buf, "xyz", 11);
    REQUIRE(result == nullptr);
  }

  SECTION("match constrained by limit") {
    char *result = mempbrk(buf, "w", 5);
    REQUIRE(result == nullptr);
  }

  SECTION("match at limit boundary") {
    char *result = mempbrk(buf, "w", 7);
    REQUIRE(result != nullptr);
    REQUIRE(*result == 'w');
    REQUIRE(result == buf + 6);
  }
}

TEST_CASE("mempbrk: edge cases") {
  SECTION("zero limit") {
    char *result = mempbrk("abc", "a", 0);
    REQUIRE(result == nullptr);
  }

  SECTION("null source") {
    char *result = mempbrk(nullptr, "a", 5);
    REQUIRE(result == nullptr);
  }

  SECTION("null accept") {
    char *result = mempbrk("abc", nullptr, 3);
    REQUIRE(result == nullptr);
  }

  SECTION("empty accept") {
    char *result = mempbrk("abc", "", 3);
    REQUIRE(result == nullptr);
  }
}

TEST_CASE("memstr: basic search") {
  const char *buf = "hello world";

  SECTION("find substring") {
    char *result = memstr(buf, "world", 11);
    REQUIRE(result != nullptr);
    REQUIRE(result == buf + 6);
  }

  SECTION("find at start") {
    char *result = memstr(buf, "hello", 11);
    REQUIRE(result != nullptr);
    REQUIRE(result == buf);
  }

  SECTION("no match") {
    char *result = memstr(buf, "xyz", 11);
    REQUIRE(result == nullptr);
  }

  SECTION("empty needle returns source") {
    char *result = memstr(buf, "", 11);
    REQUIRE(result == buf);
  }

  SECTION("single char needle") {
    char *result = memstr(buf, "w", 11);
    REQUIRE(result != nullptr);
    REQUIRE(result == buf + 6);
  }

  SECTION("match constrained by limit") {
    char *result = memstr(buf, "world", 8);
    REQUIRE(result == nullptr);
  }
}

TEST_CASE("memstr: edge cases") {
  SECTION("zero limit") {
    char *result = memstr("abc", "a", 0);
    REQUIRE(result == nullptr);
  }

  SECTION("null source") {
    char *result = memstr(nullptr, "a", 5);
    REQUIRE(result == nullptr);
  }

  SECTION("null needle") {
    char *result = memstr("abc", nullptr, 3);
    REQUIRE(result == nullptr);
  }
}

TEST_CASE("memspn: span of accepted chars") {
  SECTION("all accepted") {
    size_t n = memspn("aaabbb", "ab", 6);
    REQUIRE(n == 6);
  }

  SECTION("partial match") {
    size_t n = memspn("aacbb", "a", 5);
    REQUIRE(n == 2);
  }

  SECTION("no match at start") {
    size_t n = memspn("xyzabc", "abc", 6);
    REQUIRE(n == 0);
  }

  SECTION("constrained by limit") {
    size_t n = memspn("aaaa", "a", 2);
    REQUIRE(n == 2);
  }
}

TEST_CASE("memspn: edge cases") {
  SECTION("zero limit") {
    size_t n = memspn("abc", "a", 0);
    REQUIRE(n == 0);
  }

  SECTION("null source") {
    size_t n = memspn(nullptr, "a", 5);
    REQUIRE(n == 0);
  }

  SECTION("null accept") {
    size_t n = memspn("abc", nullptr, 3);
    REQUIRE(n == 0);
  }

  SECTION("empty accept") {
    size_t n = memspn("abc", "", 3);
    REQUIRE(n == 0);
  }
}

TEST_CASE("memcspn: span of rejected chars") {
  SECTION("reject at start") {
    size_t n = memcspn("xyzabc", "x", 6);
    REQUIRE(n == 0);
  }

  SECTION("reject in middle") {
    size_t n = memcspn("abcxyz", "x", 6);
    REQUIRE(n == 3);
  }

  SECTION("no reject chars found") {
    size_t n = memcspn("abcdef", "xyz", 6);
    REQUIRE(n == 6);
  }

  SECTION("constrained by limit") {
    size_t n = memcspn("abcxyz", "x", 2);
    REQUIRE(n == 2);
  }
}

TEST_CASE("memcspn: edge cases") {
  SECTION("zero limit") {
    size_t n = memcspn("abc", "a", 0);
    REQUIRE(n == 0);
  }

  SECTION("null source") {
    size_t n = memcspn(nullptr, "a", 5);
    REQUIRE(n == 0);
  }

  SECTION("null reject") {
    size_t n = memcspn("abc", nullptr, 3);
    REQUIRE(n == 0);
  }

  SECTION("empty reject returns limit") {
    size_t n = memcspn("abc", "", 3);
    REQUIRE(n == 3);
  }
}
