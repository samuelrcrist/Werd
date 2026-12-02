/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// Example "smoke test" (can be deleted)
TEST(WerdTest, smoke_test) {
  Werd game("Secret");
  ASSERT_EQ( true, game.guess("Secret") );
}

TEST(WerdTest, exact_match) {
	Werd game("Test");
	ASSERT_TRUE(game.guess("Test"));
}

TEST(WerdTest, incorrect_match) {
	Werd game("Test");
	ASSERT_FALSE(game.guess("False"));
}

TEST(WerdTest, guess_case_mismatch) {
	Werd game("Test");
	ASSERT_FALSE(game.guess("test"));
}

TEST(WerdTest, special_characters_in_both) {
	Werd game("Test!");
	ASSERT_TRUE(game.guess("Test!"));
}

TEST(WerdTest, special_characters_incorrect_guess) {
	Werd game("Test!");
	ASSERT_FALSE(game.guess("Test?"));
}

TEST(WerdTest, empty_guess) {
	Werd game("Test");
	ASSERT_FALSE(game.guess(""));
}

TEST(WerdTest, empty_word_empty_guess) {
	Werd game("");
	ASSERT_TRUE(game.guess(""));
}

TEST(WerdTest, empty_word_non_empty_guess) {
	Werd game("");
	ASSERT_FALSE(game.guess("Test"));
}


TEST(WerdTest, no_guesses) {
	Werd game("Test");
	int actual = game.guesses();
	ASSERT_EQ(0, actual);
}

TEST(WerdTest, correct_guess_increments) {
	Werd game("Test");
	game.guess("Test");
	int actual = game.guesses();
	ASSERT_EQ(1, actual);
}

TEST(WerdTest, incorrect_guess_increments) {
	Werd game("Test");
	game.guess("fail");
	int actual = game.guesses();
	ASSERT_EQ(1, actual);
}

TEST(WerdTest, correct_guess_distance) {
	Werd game("Test");
	int actual = game.distance("Test");
	ASSERT_EQ(0, actual);
}

TEST(WerdTest, incorrect_guess_distance) {
	Werd game("Test");
	int actual = game.distance("Test1");
	ASSERT_EQ(4, actual);
}

TEST(WerdTest, empty_guess_distance) { 
	Werd game("Test");
	int actual = game.distance("");
	ASSERT_EQ(4, actual);
}

TEST(WerdTest, guess_one_shorter) {
	Werd game("Test");
	int actual = game.distance("not");
	ASSERT_EQ(4, actual);
}
