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

#include "zm_exception.h"

class TestException : public Exception {
 public:
  using Exception::INFO;
  using Exception::WARNING;
  using Exception::ERROR;
  using Exception::FATAL;
  using Exception::Exception;
};

TEST_CASE("Exception: default severity is ERROR") {
  TestException e("something went wrong");

  REQUIRE(e.getMessage() == "something went wrong");
  REQUIRE(e.isError() == true);
  REQUIRE(e.isInfo() == false);
  REQUIRE(e.isWarning() == false);
  REQUIRE(e.isFatal() == false);
}

TEST_CASE("Exception: INFO severity") {
  TestException e("info message", TestException::INFO);

  REQUIRE(e.getMessage() == "info message");
  REQUIRE(e.isInfo() == true);
  REQUIRE(e.isWarning() == false);
  REQUIRE(e.isError() == false);
  REQUIRE(e.isFatal() == false);
}

TEST_CASE("Exception: WARNING severity") {
  TestException e("warning message", TestException::WARNING);

  REQUIRE(e.getMessage() == "warning message");
  REQUIRE(e.isInfo() == false);
  REQUIRE(e.isWarning() == true);
  REQUIRE(e.isError() == false);
  REQUIRE(e.isFatal() == false);
}

TEST_CASE("Exception: FATAL severity") {
  TestException e("fatal message", TestException::FATAL);

  REQUIRE(e.getMessage() == "fatal message");
  REQUIRE(e.isInfo() == false);
  REQUIRE(e.isWarning() == false);
  REQUIRE(e.isError() == false);
  REQUIRE(e.isFatal() == true);
}

TEST_CASE("Exception: empty message") {
  TestException e("");

  REQUIRE(e.getMessage() == "");
  REQUIRE(e.isError() == true);
}

TEST_CASE("Exception: getSeverity") {
  TestException info("i", TestException::INFO);
  TestException warn("w", TestException::WARNING);
  TestException err("e", TestException::ERROR);
  TestException fatal("f", TestException::FATAL);

  REQUIRE(info.getSeverity() == TestException::INFO);
  REQUIRE(warn.getSeverity() == TestException::WARNING);
  REQUIRE(err.getSeverity() == TestException::ERROR);
  REQUIRE(fatal.getSeverity() == TestException::FATAL);
}
