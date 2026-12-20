#include <cstdio>
#include <stack>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

/*
 * This algorithm doesn't work for inputs like:
 * A is at 0,0
 * B is between A and C
 * C is between B and D
 * D is at 3,3
 *
 * The "right" way to do things is to set up a system of linear equations,
 * but hopefully the input is simple enough that that's not necessary.
 */

enum relation_type {
    RELATIVE,
    BETWEEN
};

struct location_relation {
    relation_type type;
    int location1;
    int location2;
    int location3;
};

struct point {
    int x;
    int y;
};

int read_location_id(unordered_map<string, int>& ids, int& num_locations) {
    char location_buffer[1001];
    if (scanf("%1000s", &location_buffer) != 1) {
        return -1;
    }
    string location_string(location_buffer);
    if (ids.count(location_string) == 0) {
        ids[location_string] = num_locations++;
    }
    return ids[location_string];
}

int main() {

    unordered_map<string, int> ids;
    unordered_map<int, point> known_locations;
    int num_locations = 0;

    vector<location_relation> relations;
    unordered_map<int, vector<int>> relations_involving_id;

    stack<int> determined_locations;

    char location_buffer[1001];
    char relation_string[8];
    int x, y;
    
    int location1 = read_location_id(ids, num_locations);
    while (location1 != -1) {
        scanf(" is ");
        if (scanf("%d,%d", &x, &y) == 2) {
            int location2 = num_locations;
            known_locations[num_locations++] = point{.x = x, .y = y};
            scanf(" from ");
            int location3 = read_location_id(ids, num_locations);
            relations.emplace_back(relation_type::RELATIVE, location1, location2, location3);
            relations_involving_id[location1].push_back(relations.size() - 1);
            relations_involving_id[location3].push_back(relations.size() - 1);
        }
        else {
            scanf("%7s", &relation_string);
            if (relation_string[0] == 'a') {
                scanf("%d,%d", &x, &y);
                known_locations[location1] = point{.x = x, .y = y};
                determined_locations.push(location1);
            }
            else {
                int location2 = read_location_id(ids, num_locations);
                scanf(" and ");
                int location3 = read_location_id(ids, num_locations);
                relations.emplace_back(relation_type::BETWEEN, location1, location2, location3);
                relations_involving_id[location1].push_back(relations.size() - 1);
                relations_involving_id[location2].push_back(relations.size() - 1);
                relations_involving_id[location3].push_back(relations.size() - 1);
            }
        }

        location1 = read_location_id(ids, num_locations);
    }

    while (!determined_locations.empty()) {
        int location = determined_locations.top();
        determined_locations.pop();

        for (const int involved_relation : relations_involving_id[location]) {
            const location_relation relationship = relations[involved_relation];
            if (known_locations.count(relationship.location1) + 
                known_locations.count(relationship.location2) + 
                known_locations.count(relationship.location3) != 2
            ) continue;

            if (known_locations.count(relationship.location1) == 0) {
                determined_locations.push(relationship.location1);
                point location2 = known_locations[relationship.location2];
                point location3 = known_locations[relationship.location3];
                if (relationship.type == relation_type::RELATIVE) {
                    known_locations[relationship.location1] = point{
                        .x = location2.x + location3.x,
                        .y = location2.y + location3.y
                    };
                }
                else {
                    known_locations[relationship.location1] = point{
                        .x = (location2.x + location3.x) / 2,
                        .y = (location2.y + location3.y) / 2
                    };
                }
            }

            if (known_locations.count(relationship.location2) == 0) {
                determined_locations.push(relationship.location2);
                point location1 = known_locations[relationship.location1];
                point location3 = known_locations[relationship.location3];
                known_locations[relationship.location2] = point{
                    .x = 2 * location1.x - location3.x,
                    .y = 2 * location1.y - location3.y
                };
            }

            if (known_locations.count(relationship.location3) == 0) {
                determined_locations.push(relationship.location3);
                point location1 = known_locations[relationship.location1];
                point location2 = known_locations[relationship.location2];
                if (relationship.type == relation_type::RELATIVE) {
                    known_locations[relationship.location3] = point{
                        .x = location1.x - location2.x,
                        .y = location1.y - location2.y
                    };
                }
                else {
                    known_locations[relationship.location3] = point{
                        .x = 2 * location1.x - location2.x,
                        .y = 2 * location1.y - location2.y
                    };
                }
            }
        }
    }

    int shovel_id = ids["SHOVEL"];
    point shovel_location = known_locations[shovel_id];
    printf("%d,%d\n", shovel_location.x, shovel_location.y);

    return 0;
}
