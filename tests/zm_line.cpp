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

#include "zm_line.h"

TEST_CASE("LineSegment: construction") {
  LineSegment seg({1, 2}, {3, 4});

  REQUIRE(seg.start_ == Vector2(1, 2));
  REQUIRE(seg.end_ == Vector2(3, 4));
}

TEST_CASE("Line: construction from two points") {
  Line line({0, 0}, {1, 1});

  SECTION("point on the line is colinear") {
    REQUIRE(line.IsPointLeftOfOrColinear({2, 2}) == true);
  }

  SECTION("point to the left") {
    REQUIRE(line.IsPointLeftOfOrColinear({0, 1}) == true);
  }

  SECTION("point to the right") {
    REQUIRE(line.IsPointLeftOfOrColinear({1, 0}) == false);
  }
}

TEST_CASE("Line: construction from LineSegment") {
  LineSegment seg({0, 0}, {1, 1});
  Line line(seg);

  REQUIRE(line.IsPointLeftOfOrColinear({2, 2}) == true);
  REQUIRE(line.IsPointLeftOfOrColinear({0, 1}) == true);
  REQUIRE(line.IsPointLeftOfOrColinear({1, 0}) == false);
}

TEST_CASE("Line: IsPointLeftOfOrColinear") {
  SECTION("horizontal line") {
    Line line({0, 0}, {1, 0});

    REQUIRE(line.IsPointLeftOfOrColinear({5, 0}) == true);
    REQUIRE(line.IsPointLeftOfOrColinear({0, 1}) == true);
    REQUIRE(line.IsPointLeftOfOrColinear({0, -1}) == false);
  }

  SECTION("vertical line") {
    Line line({0, 0}, {0, 1});

    REQUIRE(line.IsPointLeftOfOrColinear({0, 5}) == true);
    REQUIRE(line.IsPointLeftOfOrColinear({-1, 0}) == true);
    REQUIRE(line.IsPointLeftOfOrColinear({1, 0}) == false);
  }
}

TEST_CASE("Line: Intersection") {
  SECTION("perpendicular lines at origin") {
    Line l1({0, 0}, {1, 0});
    Line l2({0, 0}, {0, 1});

    Vector2 p = l1.Intersection(l2);
    REQUIRE(p.x_ == 0);
    REQUIRE(p.y_ == 0);
  }

  SECTION("perpendicular lines offset") {
    Line l1({0, 0}, {1, 0});
    Line l2({5, -5}, {5, 5});

    Vector2 p = l1.Intersection(l2);
    REQUIRE(p.x_ == 5);
    REQUIRE(p.y_ == 0);
  }

  SECTION("diagonal lines") {
    Line l1({0, 0}, {2, 2});
    Line l2({2, 0}, {0, 2});

    Vector2 p = l1.Intersection(l2);
    REQUIRE(p.x_ == 1);
    REQUIRE(p.y_ == 1);
  }

  SECTION("parallel lines return Inf") {
    Line l1({0, 0}, {1, 0});
    Line l2({0, 1}, {1, 1});

    Vector2 p = l1.Intersection(l2);
    REQUIRE(p == Vector2::Inf());
  }

  SECTION("overlapping lines return Inf") {
    Line l1({0, 0}, {1, 0});
    Line l2({2, 0}, {3, 0});

    Vector2 p = l1.Intersection(l2);
    REQUIRE(p == Vector2::Inf());
  }
}
