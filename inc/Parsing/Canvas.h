#pragma once

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>

#include "Turtle/Turtle.h"

class Canvas {
public:
    static void draw(const Turtle& turtle, const std::string& path)
    {
        const std::filesystem::path outputPath(path);
        if (!outputPath.parent_path().empty()) {
            std::filesystem::create_directories(outputPath.parent_path());
        }

        constexpr double canvasWidth = 800.0;
        constexpr double canvasHeight = 600.0;
        constexpr double margin = 24.0;
        const auto& segments = turtle.getSegments();

        double minX = 0.0;
        double maxX = 0.0;
        double minY = 0.0;
        double maxY = 0.0;
        if (!segments.empty()) {
            minX = maxX = segments.front().startX;
            minY = maxY = segments.front().startY;
        }
        for (const auto& segment : segments) {
            minX = std::min({minX, segment.startX, segment.endX});
            maxX = std::max({maxX, segment.startX, segment.endX});
            minY = std::min({minY, segment.startY, segment.endY});
            maxY = std::max({maxY, segment.startY, segment.endY});
        }

        const double rangeX = maxX - minX;
        const double rangeY = maxY - minY;
        const double scale = std::min(
            (canvasWidth - 2.0 * margin) / (rangeX > 0.0 ? rangeX : 1.0),
            (canvasHeight - 2.0 * margin) / (rangeY > 0.0 ? rangeY : 1.0));
        const double offsetX = (canvasWidth - rangeX * scale) / 2.0;
        const double offsetY = (canvasHeight - rangeY * scale) / 2.0;
        const auto canvasX = [&](double x) { return offsetX + (x - minX) * scale; };
        const auto canvasY = [&](double y) { return offsetY + (maxY - y) * scale; };

        std::ofstream output(outputPath);
        if (!output) {
            throw std::runtime_error("Unable to create SVG plot: " + path);
        }
        output << std::fixed << std::setprecision(3)
               << "<svg xmlns=\"http://www.w3.org/2000/svg\" "
               << "width=\"800\" height=\"600\" viewBox=\"0 0 800 600\">\n"
               << "  <rect width=\"800\" height=\"600\" fill=\"white\"/>\n"
               << "  <g fill=\"none\" stroke=\"#1769aa\" stroke-width=\"2\" "
               << "stroke-linecap=\"round\" stroke-linejoin=\"round\">\n";
        for (const auto& segment : segments) {
            output << "    <line x1=\"" << canvasX(segment.startX)
                   << "\" y1=\"" << canvasY(segment.startY)
                   << "\" x2=\"" << canvasX(segment.endX)
                   << "\" y2=\"" << canvasY(segment.endY) << "\"/>\n";
        }
        output << "  </g>\n</svg>\n";
        if (!output) {
            throw std::runtime_error("Failed while writing SVG plot: " + path);
        }
    }
};
