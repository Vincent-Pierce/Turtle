#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>
#include "Turtle/Turtle.h"
#include "MockTurtle.h"
#include "Parsing/Interpreter.h"
#include "Parsing/Parser.h"
#include "Parsing/Client.h"
#include "Parsing/AstDistanceVisitor.h"
#include "ForwardCommand.h"
#include "MoveCommand.h"
#include "TurnCommand.h"
#include "ResizeCommand.h"

// Test that the default constructor initializes the turtle correctly
TEST(TurtleTest, DefaultConstructor)
{
    Turtle turtle;
    EXPECT_NEAR(turtle.getPosition().getX(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 1.0, 1e-9);
    EXPECT_FALSE(turtle.getPen().isDown());
}

// Test parameterized constructor and custom values
TEST(TurtleTest, ParameterizedConstructor)
{
    Position pos(10.5, -20.5);
    Direction dir(1.0, 0.0);
    Turtle turtle(pos, dir);
    
    EXPECT_NEAR(turtle.getPosition().getX(), 10.5, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), -20.5, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 1.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 0.0, 1e-9);
}

// Test forward movement and pen state transition
TEST(TurtleTest, ForwardMovement)
{
    Turtle turtle;
    turtle.forward(10.0);
    
    // Initial dir is (0, 1). Moving 10 steps should put it at (0, 10)
    EXPECT_NEAR(turtle.getPosition().getX(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 10.0, 1e-9);
    EXPECT_TRUE(turtle.getPen().isDown());
    
    // Test negative steps contract violation
    EXPECT_THROW(turtle.forward(-5.0), std::invalid_argument);
}

// Test move movement and pen state transition
TEST(TurtleTest, MoveMovement)
{
    Turtle turtle;
    turtle.forward(5.0); // Pen down
    EXPECT_TRUE(turtle.getPen().isDown());
    
    turtle.move(10.0); // Moves and lifts pen
    EXPECT_NEAR(turtle.getPosition().getX(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 15.0, 1e-9);
    EXPECT_FALSE(turtle.getPen().isDown());
    
    // Test negative steps contract violation
    EXPECT_THROW(turtle.move(-1.0), std::invalid_argument);
}

// Test rotation with trigonometric operations
TEST(TurtleTest, TurnRotation)
{
    Turtle turtle; // Starts facing (0, 1)
    
    const double PI = 3.14159265358979323846;
    turtle.turn(PI / 2.0); // Rotate 90 degrees counter-clockwise
    
    // Facing direction should be (-1, 0)
    EXPECT_NEAR(turtle.getDirection().getXDelta(), -1.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 0.0, 1e-9);
    
    turtle.forward(5.0);
    EXPECT_NEAR(turtle.getPosition().getX(), -5.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
}

// Test resize scaling of direction delta
TEST(TurtleTest, ResizeScaling)
{
    Turtle turtle; // Starts facing (0, 1)
    turtle.resize(2.5);
    
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 2.5, 1e-9);
    
    turtle.forward(2.0);
    EXPECT_NEAR(turtle.getPosition().getY(), 5.0, 1e-9);
    
    // Test negative scaling contract violation
    EXPECT_THROW(turtle.resize(-2.0), std::invalid_argument);
    EXPECT_THROW(turtle.resize(0.0), std::invalid_argument);
}

// Test Command abstraction classes (Command Pattern)
TEST(CommandPatternTest, ExecutingCommands)
{
    Turtle turtle;
    
    // ForwardCommand
    ForwardCommand fwd(10.0);
    fwd.execute(turtle);
    EXPECT_NEAR(turtle.getPosition().getY(), 10.0, 1e-9);
    EXPECT_TRUE(turtle.getPen().isDown());
    
    // TurnCommand (90 degrees counter-clockwise)
    const double PI = 3.14159265358979323846;
    TurnCommand turn(PI / 2.0);
    turn.execute(turtle);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), -1.0, 1e-9);
    
    // MoveCommand
    MoveCommand mv(5.0);
    mv.execute(turtle);
    EXPECT_NEAR(turtle.getPosition().getX(), -5.0, 1e-9);
    EXPECT_FALSE(turtle.getPen().isDown());
    
    // ResizeCommand
    ResizeCommand sz(0.5);
    sz.execute(turtle);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), -0.5, 1e-9);
}

TEST(InterpreterTest, InterpretsPolygonTextFile)
{
    const auto testsDirectory = std::filesystem::path(__FILE__).parent_path();
    const auto polygonFile = testsDirectory / "POLYGON";
    const auto svgFile = testsDirectory / "assets" / "POLYGON.svg";
    Turtle turtle;

    Interpreter(polygonFile.string()).interpret(turtle);

    EXPECT_NEAR(turtle.getPosition().getX(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 1.0, 1e-9);
    EXPECT_TRUE(turtle.getPen().isDown());

    auto syntaxTree = Interpreter(polygonFile.string()).parse();
    Turtle distanceTurtle;
    AstDistanceVisitor distanceVisitor(distanceTurtle);
    distanceVisitor.run(*syntaxTree);
    EXPECT_NEAR(distanceVisitor.getTotalDistance(), 5.0, 1e-9);

    std::ifstream svg(svgFile);
    ASSERT_TRUE(svg);
    const std::string content(
        (std::istreambuf_iterator<char>(svg)),
        std::istreambuf_iterator<char>());
    std::size_t lineCount = 0;
    for (std::size_t position = 0;
         (position = content.find("<line ", position)) != std::string::npos;
         position += 6) {
        ++lineCount;
    }
    EXPECT_NE(content.find("<svg "), std::string::npos);
    EXPECT_EQ(lineCount, 5);
}

TEST(InterpreterTest, ParsesTextFileIntoExecutableSyntaxTree)
{
    const auto starFile =
        std::filesystem::path(__FILE__).parent_path() / "STAR";
    auto syntaxTree = Parser(starFile.string()).parse();
    ASSERT_NE(syntaxTree, nullptr);

    Turtle turtle;
    auto visitor = Client().run(*syntaxTree, turtle);

    EXPECT_EQ(turtle.getSegments().size(), 5);
    EXPECT_NEAR(turtle.getPosition().getX(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
}

TEST(InterpreterTest, ExecutionVisitorUsesMockTurtleWithoutRendering)
{
    const auto commandFile =
        std::filesystem::path(__FILE__).parent_path() / "STEPPING.txt";
    auto syntaxTree = Parser(commandFile.string()).parse();
    testing::NiceMock<MockTurtle> turtle;
    constexpr double pi = 3.14159265358979323846;

    EXPECT_CALL(turtle, forward(1.0)).Times(5);
    EXPECT_CALL(turtle, move(1.0)).Times(10);
    EXPECT_CALL(turtle, turn(testing::DoubleNear(pi / 2.0, 1e-9))).Times(10);
    EXPECT_CALL(turtle, turn(testing::DoubleNear(pi, 1e-9))).Times(5);

    const auto visitor = Client().run(*syntaxTree, turtle);

    EXPECT_EQ(visitor.getStepCount(), 30);
    EXPECT_EQ(turtle.getSegments().size(), 5);
    EXPECT_NEAR(turtle.getPosition().getX(), -5.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 1.0, 1e-9);
    EXPECT_FALSE(turtle.getPen().isDown());
}

TEST(InterpreterTest, ParsesScaleAndForwardCommandsFromTextFile)
{
    const auto commandFile =
        std::filesystem::path(__FILE__).parent_path() / "interpreter_scale.txt";
    auto syntaxTree = Interpreter(commandFile.string()).parse();
    Turtle turtle;

    AstExecutionVisitor visitor(turtle);
    visitor.run(*syntaxTree);

    EXPECT_NEAR(turtle.getDirection().getYDelta(), 2.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 4.0, 1e-9);
    EXPECT_EQ(turtle.getSegments().size(), 1);
}

TEST(InterpreterTest, DistanceVisitorCountsTravelAlongAClosedPath)
{
    const auto commandFile =
        std::filesystem::path(__FILE__).parent_path() / "interpreter_distance.txt";
    auto syntaxTree = Interpreter(commandFile.string()).parse();
    Turtle turtle;
    AstDistanceVisitor visitor(turtle);

    visitor.run(*syntaxTree);

    EXPECT_NEAR(visitor.getTotalDistance(), 8.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getX(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 1.0, 1e-9);
    EXPECT_FALSE(turtle.getPen().isDown());
    EXPECT_TRUE(turtle.getSegments().empty());
}

TEST(InterpreterTest, ExecutionVisitorStepsThroughProgramAndRestoresMementos)
{
    const auto testsDirectory = std::filesystem::path(__FILE__).parent_path();
    const auto commandFile = testsDirectory / "STEPPING.txt";
    const auto svgPath =
        testsDirectory / "assets" / "STEPPING.svg";

    Turtle turtle;
    auto visitor = Interpreter(commandFile.string()).run(turtle);

    visitor.rewind();
    EXPECT_TRUE(turtle.getSegments().empty());
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
    EXPECT_FALSE(turtle.getPen().isDown());

    std::vector<std::size_t> segmentCounts{turtle.getSegments().size()};
    std::size_t renderedLineCount = 0;
    for (std::size_t step = 0; step < visitor.getStepCount(); ++step) {
        const std::size_t previousSegmentCount = turtle.getSegments().size();
        ASSERT_TRUE(visitor.stepForward());
        segmentCounts.push_back(turtle.getSegments().size());

        if (turtle.getSegments().size() == previousSegmentCount) {
            continue;
        }

        Canvas::draw(turtle, svgPath.string());
        std::ifstream svg(svgPath);
        ASSERT_TRUE(svg);
        const std::string content(
            (std::istreambuf_iterator<char>(svg)),
            std::istreambuf_iterator<char>());
        renderedLineCount = 0;
        for (std::size_t position = 0;
             (position = content.find("<line ", position)) != std::string::npos;
             position += 6) {
            ++renderedLineCount;
        }
        EXPECT_EQ(renderedLineCount, turtle.getSegments().size());

        std::cout << "Drew line " << renderedLineCount
                  << ". Open tests/assets/STEPPING.svg to watch the turtle draw. "
                     "Enter any keystroke, then press Enter for the next line: "
                  << std::flush;
        std::string input;
        ASSERT_TRUE(std::getline(std::cin, input))
            << "Input ended before the star drawing was complete";
        std::cout << "Keystroke received. Drawing the next line..."
                  << std::endl;
    }

    EXPECT_EQ(renderedLineCount, 5);
    EXPECT_EQ(turtle.getSegments().size(), 5);
    EXPECT_FALSE(visitor.stepForward());

    while (visitor.getCurrentStep() > 0) {
        const std::size_t expectedSegments =
            segmentCounts[visitor.getCurrentStep() - 1];
        ASSERT_TRUE(visitor.stepBackward());
        EXPECT_EQ(turtle.getSegments().size(), expectedSegments);
    }
    EXPECT_FALSE(visitor.stepBackward());
    EXPECT_TRUE(turtle.getSegments().empty());
    EXPECT_FALSE(turtle.getPen().isDown());
}

TEST(InterpreterTest, InterpretsStarTextFile)
{
    const auto testsDirectory = std::filesystem::path(__FILE__).parent_path();
    const auto starFile = testsDirectory / "STAR";
    const auto svgFile = testsDirectory / "assets" / "STAR.svg";
    Turtle turtle;

    Interpreter(starFile.string()).interpret(turtle);

    EXPECT_NEAR(turtle.getPosition().getX(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getPosition().getY(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 1.0, 1e-9);
    EXPECT_EQ(turtle.getSegments().size(), 5);
    EXPECT_TRUE(turtle.getPen().isDown());

    std::ifstream svg(svgFile);
    ASSERT_TRUE(svg);
    const std::string content(
        (std::istreambuf_iterator<char>(svg)),
        std::istreambuf_iterator<char>());
    std::size_t lineCount = 0;
    for (std::size_t position = 0;
         (position = content.find("<line ", position)) != std::string::npos;
         position += 6) {
        ++lineCount;
    }
    EXPECT_NE(content.find("<svg "), std::string::npos);
    EXPECT_EQ(lineCount, 5);
}

TEST(InterpreterTest, InterpretsSpiralTextFile)
{
    const auto testsDirectory = std::filesystem::path(__FILE__).parent_path();
    const auto spiralFile = testsDirectory / "SPIRAL";
    const auto svgFile = testsDirectory / "assets" / "SPIRAL.svg";
    Turtle turtle;

    std::ifstream source(spiralFile);
    ASSERT_TRUE(source);
    std::string declarations;
    ASSERT_TRUE(std::getline(source, declarations));
    const auto repeatVariable = declarations.find("N = ");
    ASSERT_NE(repeatVariable, std::string::npos);
    const auto expectedSegments = static_cast<std::size_t>(
        std::stod(declarations.substr(repeatVariable + 4)));

    Interpreter(spiralFile.string()).interpret(turtle);

    ASSERT_EQ(turtle.getSegments().size(), expectedSegments);
    EXPECT_TRUE(turtle.getPen().isDown());
    EXPECT_TRUE(std::isfinite(turtle.getPosition().getX()));
    EXPECT_TRUE(std::isfinite(turtle.getPosition().getY()));
    EXPECT_TRUE(std::isfinite(turtle.getDirection().getXDelta()));
    EXPECT_TRUE(std::isfinite(turtle.getDirection().getYDelta()));

    std::ifstream svg(svgFile);
    ASSERT_TRUE(svg);
    const std::string content(
        (std::istreambuf_iterator<char>(svg)),
        std::istreambuf_iterator<char>());
    std::size_t lineCount = 0;
    for (std::size_t position = 0;
         (position = content.find("<line ", position)) != std::string::npos;
         position += 6) {
        ++lineCount;
    }
    EXPECT_NE(content.find("<svg "), std::string::npos);
    EXPECT_EQ(lineCount, expectedSegments);
}

TEST(InterpreterTest, InterpretsWheelTextFile)
{
    const auto testsDirectory = std::filesystem::path(__FILE__).parent_path();
    const auto wheelFile = testsDirectory / "WHEEL";
    const auto svgFile = testsDirectory / "assets" / "WHEEL.svg";
    Turtle turtle;

    Interpreter(wheelFile.string()).interpret(turtle);

    ASSERT_EQ(turtle.getSegments().size(), 45);
    EXPECT_TRUE(turtle.getPen().isDown());
    EXPECT_TRUE(std::isfinite(turtle.getPosition().getX()));
    EXPECT_TRUE(std::isfinite(turtle.getPosition().getY()));
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 1.0, 1e-9);

    std::ifstream svg(svgFile);
    ASSERT_TRUE(svg);
    const std::string content(
        (std::istreambuf_iterator<char>(svg)),
        std::istreambuf_iterator<char>());
    std::size_t lineCount = 0;
    for (std::size_t position = 0;
         (position = content.find("<line ", position)) != std::string::npos;
         position += 6) {
        ++lineCount;
    }
    EXPECT_NE(content.find("<svg "), std::string::npos);
    EXPECT_EQ(lineCount, 45);
}

TEST(InterpreterTest, InterpretsRossetteTextFile)
{
    const auto testsDirectory = std::filesystem::path(__FILE__).parent_path();
    const auto rossetteFile = testsDirectory / "ROSSETTE";
    const auto svgFile = testsDirectory / "assets" / "ROSSETTE.svg";
    Turtle turtle;

    Interpreter(rossetteFile.string()).interpret(turtle);

    ASSERT_EQ(turtle.getSegments().size(), 400);
    EXPECT_TRUE(turtle.getPen().isDown());
    EXPECT_TRUE(std::isfinite(turtle.getPosition().getX()));
    EXPECT_TRUE(std::isfinite(turtle.getPosition().getY()));
    EXPECT_NEAR(turtle.getDirection().getXDelta(), 0.0, 1e-9);
    EXPECT_NEAR(turtle.getDirection().getYDelta(), 1.0, 1e-9);

    std::ifstream svg(svgFile);
    ASSERT_TRUE(svg);
    const std::string content(
        (std::istreambuf_iterator<char>(svg)),
        std::istreambuf_iterator<char>());
    std::size_t lineCount = 0;
    for (std::size_t position = 0;
         (position = content.find("<line ", position)) != std::string::npos;
         position += 6) {
        ++lineCount;
    }
    EXPECT_NE(content.find("<svg "), std::string::npos);
    EXPECT_EQ(lineCount, 400);
}
