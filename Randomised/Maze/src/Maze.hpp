#ifndef MAZE_HPP
#define MAZE_HPP

#include <string>

struct PositionInfo;


void ExploreMaze();

void ExploreMazeRandomly();


void MazeGenOneImage(const std::string &graphName, const std::string &fileName, long seqNo);
#endif
