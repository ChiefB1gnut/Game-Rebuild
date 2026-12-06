#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

//First Area
const string cathedral_cellar_cell[4] = {
    "--------------",
    "| Cathedral  |",
    "|  Cellar    |",
    "--------------" };
const string cathedral_back_room_cell[4] = {
    "--------------",
    "| Cathedral  |",
    "| Back Room  |",
    "--------------" };
const string main_cathedral_cell[4] = {
    "--------------",
    "|    Main    |",
    "| Cathedral  |",
    "--------------" };
const string worn_courtyard_cell[4] = {
    "--------------",
    "|    Worn    |",
    "| Courtyard  |",
    "--------------" };
const string town_outskirts_cell[4] = {
    "--------------",
    "|    Town    |",
    "| Outskirts  |",
    "--------------" };
const string town_square_cell[4] = {
    "--------------",
    "|    Town    |",
    "|   Square   |",
    "--------------" };
const string boarded_guard_post_cell[4] = {
    "--------------",
    "|  Boarded   |",
    "| Guard Post |",
    "--------------" };
const string street_stall_cell[4] = {
    "--------------",
    "|   Street   |",
    "|   Stall    |",
    "--------------" };
const string back_alley_cell[4] = {
    "--------------",
    "|    Back    |",
    "|   Alley    |",
    "--------------" };
const string abandoned_tent_cell[4] = {
    "--------------",
    "| Abandoned  |",
    "|    Tent    |",
    "--------------" };
const string main_street_cell[4] = {
    "--------------",
    "|    Main    |",
    "|   Street   |",
    "--------------" };
const string boarded_house_cell[4] = {
    "--------------",
    "|  Boarded   |",
    "|   House    |",
    "--------------" };
const string ruined_smithy_cell[4] = {
    "--------------",
    "|   Ruined   |",
    "|   Smithy   |",
    "--------------" };
const string town_gate_cell[4] = {
    "--------------",
    "|    Town    |",
    "|    Gate    |",
    "--------------" };

// Second area
const string woodlands_cell[4] = {
    "--------------",
    "| Woodlands  |",
    "|            |",
    "--------------" };
const string beaten_path_cell[4] = {
    "--------------",
    "|   Beaten   |",
    "|    Path    |",
    "--------------" };
const string rundown_shack_cell[4] = {
    "--------------",
    "|  Rundown   |",
    "|   Shack    |",
    "--------------" };
const string trade_path_cell[4] = {
    "--------------",
    "|   Trade    |",
    "|    Path    |",
    "--------------" };
const string merchant_wagon_cell[4] = {
    "--------------",
    "|  Merchant  |",
    "|   Wagon    |",
    "--------------" };
const string dense_forest_cell[4] = {
    "--------------",
    "|   Dense    |",
    "|   Forest   |",
    "--------------" };
const string overgrown_brush_cell[4] = {
    "--------------",
    "| Overgrown  |",
    "|   Brush    |",
    "--------------" };
const string path_cell[4] = {
    "--------------",
    "|    Path    |",
    "|            |",
    "--------------" };
const string dead_traveller_cell[4] = {
    "--------------",
    "|    Dead    |",
    "| Traveller  |",
    "--------------" };
const string journeys_end_cell[4] = {
    "--------------",
    "|  Journeys  |",
    "|    End     |",
    "--------------" };

//Utility
const string unknown_cell[4] = {
    "--------------",
    "|    ???     |",
    "|    ???     |",
    "--------------" };
const string diag_D_conn[4] = {
    "\\    ",
    " \\   ",
    "   \\ ",
    "    \\", };
const string diag_U_conn[4] = {
    "    /",
    "   / ",
    " /   ",
    "/    ", };
const string conn[4] = {
    "     ",
    " _ _ ",
    "     ",
    "     " };
const string bln_conn[4] = {
    "     ",
    "     ",
    "     ",
    "     " };
const string bln[4] = {
    "              ",
    "              ",
    "              ",
    "              " };
const string final_stretch[4] = {
    "              ",
    "_ _ _ _ _ _ _ ",
    "              ",
    "              " };


//---------------------------------
struct Exit {
    string label;          // text shown in the option list
    string target;         // id of the room it leads to
    string needs;          // flag required to see this exit ("" = always)
    const string* link;    // connector drawn on the map (nullptr = none)
    string forbids;        // flag that HIDES this exit ("" = none)          <- new
};

struct Variant {
    string needs;          // flag required for this text ("" = none)
    string forbids;        // flag that disables this text ("" = none)
    string text;
    string gives;          // flag handed to the player when this text shows ("" = none)   <- new
};

struct Room {
    string name;
    int row, col;              // position in the map grid
    const string* cell;        // the box drawn for this room
    vector<Variant> story;     // first variant whose conditions pass is shown
    vector<Exit> exits;
};

struct Game {
    map<string, Room> rooms;   // id -> room
    set<string> flags;         // items, lore, "seen_<room>" markers
    vector<string> discovered; // rooms entered so far
    vector<string> spotted;    // rooms seen from a doorway but not entered yet (drawn as ???)   <- new
    string current;            // id of the room the player is in
};

// ---------- building the world ----------
//
// FLAGS USED
//   hammer, gate_key, machete, wagon        items
//   lore1, lore2, lore3, all_lore           notes (all_lore is set automatically once all three are found)
//   seen_<room>                             set automatically after a room is entered
//
void buildWorld(Game& g)
{
    //First Area
    g.rooms["back_room"] = {
        "Cathedral Back Room", 2, 0, cathedral_back_room_cell,
        {
          // coming back after the journey with all three notes
          { "all_lore", "",
            "\nWith your newfound knowledge you return to this journey's beginning.\n"
            "You notice a room you hadn't seen in your dazed stupor.\n"
            "Do you wish to step through the entrance?" },
          // waking up (very first visit)
          { "", "seen_back_room",
            "\nYou find yourself in a neglected chamber of mossy stone and cobwebs.\n"
            "You remember nothing of why you are here but you want to know more\n"
            "about your condition." },
          // every visit after that
          { "", "",
            "\nThis is where you woke up.\n"
            "You're dazed from just waking up and see no need to poke around here\n"
            "further." }
        },
        { { "Main Cathedral", "main_cathedral", "", conn, "all_lore" },     // hidden once the player has all_lore
          { "Cathedral Cellar", "cellar", "all_lore", diag_D_conn } }       // invisible until the player has all_lore
    };

    g.rooms["main_cathedral"] = {
        "Main Cathedral", 2, 2, main_cathedral_cell,
        { { "", "",
           "\nAs you walk out of the chamber you awoke in, you are greeted by vines\n"
           "cascading across pews and rabbits scattering.\n"
           "There is a gentle multicolored light washing over everything originating\n"
           "from the stained glass on your left.\n"
           "The moon is shining brightly." } },
        { { "Worn Courtyard", "courtyard", "", conn },
          { "Cathedral Back Room", "back_room", "", conn } }
    };

    g.rooms["courtyard"] = {
        "Worn Courtyard", 2, 4, worn_courtyard_cell,
        { { "", "",
           "\nThere's a dry fountain just outside of the cathedral.\n"
           "As you get closer, you see broken glass and bandage wrappers strewn about.\n"
           "What happened here?" } },
        { { "Town Outskirts", "outskirts", "", conn },
          { "Main Cathedral", "main_cathedral", "", conn } }
    };

    g.rooms["outskirts"] = {
        "Town Outskirts", 2, 6, town_outskirts_cell,
        { { "", "",
           "\nYou made it to the outside of some small town.\n"
           "The gate has been cut and it seems like you can fit through.\n"
           "There's a small guard outpost just to the side with its windows and\n"
           "doors boarded up." } },
        { { "Town Square", "square", "", conn },
          { "Boarded Guard Post", "guard_post", "", diag_D_conn },
          { "Worn Courtyard", "courtyard", "", conn } }
    };

    g.rooms["guard_post"] = {
        "Boarded Guard Post", 4, 8, boarded_guard_post_cell,
        {
          // already read the note
          { "lore1", "",
            "\nYou've already searched the post. The planks you knocked down lie\n"
            "scattered around the entrance and there's nothing else inside." },
          // has the hammer: break in, first piece of lore
          { "hammer", "",
            "\nNow armed with a hammer you knock down the wooden planks barring the\n"
            "guard post. Inside is a note.\n\n"
            "They appeared so fast. One person went mad and started attacking the\n"
            "others. From there those who were scratched or bit started behaving\n"
            "feral too.\n"
            "There aren't many left. We keep getting picked off one by one. I\n"
            "barricaded myself in here so they can't reach me.\n"
            "I know not of my fate but it won't be at the hands of those monsters.",
            "lore1" },
          // no hammer yet
          { "", "",
            "\nYou investigate the post but it's nailed shut.\n"
            "If you had something with you to help generate enough force to shatter\n"
            "one of the boards you may be able to break the rest away." }
        },
        { { "Town Outskirts", "outskirts", "", diag_D_conn } }
    };

    g.rooms["square"] = {
        "Town Square", 2, 8, town_square_cell,
        { { "", "",
            "\nThe town is in shambles. Entire walls of buildings and marketplaces are\n"
            "collapsed.\n"
            "You see some movement that doesn't seem to be an animal. Upon further\n"
            "inspection it seems to be a person but something isn't right about them.\n"
            "\"It's best to keep a distance and avoid detection until I know what\n"
            "happened here.\"" } },
        { { "Street Stall", "stall", "", diag_U_conn },
          { "Back Alley", "alley", "", diag_D_conn },
          { "Town Outskirts", "outskirts", "", conn } }
    };

    g.rooms["stall"] = {
        "Street Stall", 0, 10, street_stall_cell,
        { { "", "",
            "\nYou scurry behind what was once the stall to some vendor.\n"
            "The crates are empty and thrown around the front, wood rotting.\n"
            "At least you avoided whatever that was in the town square.\n"
            "Time to move on." } },
        { { "Main Street", "main_street", "", diag_D_conn },
          { "Town Square", "square", "", diag_U_conn } }
    };

    g.rooms["alley"] = {
        "Back Alley", 4, 10, back_alley_cell,
        { { "", "",
            "\nWhile they are turned away you spot a dark back alley and run behind\n"
            "the houses.\n"
            "Trash litters a once lived in tent just a little ways away.\n"
            "The back alley seems to connect to a larger street." } },
        { { "Main Street", "main_street", "", diag_U_conn },
          { "Town Square", "square", "", diag_D_conn },
          { "Abandoned Tent", "abandoned_tent", "", diag_D_conn } }
    };

    g.rooms["abandoned_tent"] = {
        "Abandoned Tent", 6, 12, abandoned_tent_cell,
        {
          // first visit: second piece of lore
          { "", "lore2",
            "\nThe tent is littered with trash.\n"
            "The air around it is rancid.\n"
            "A crumpled up paper reads...\n\n"
            "They know to search in the houses. They've seen us through the windows.\n"
            "Though risky, this tent and the trash camouflage me with the\n"
            "surroundings. They can't smell me here.\n"
            "I'm so hungry....\n"
            "I'll have to leave eventually.\n"
            "I fear I may not return.",
            "lore2" },
          // later visits
          { "", "",
            "\nThe tent is littered with trash.\n"
            "The air around it is rancid. There is nothing more to find here." }
        },
        { { "Back Alley", "alley", "", diag_D_conn } }
    };

    g.rooms["main_street"] = {
        "Main Street", 2, 12, main_street_cell,
        { { "", "",
            "\nYou've found your way to the town's main street.\n"
            "Shops and houses line the street. Some are boarded up, others are\n"
            "completely destroyed, only supports still standing.\n"
            "One such derelict building appears to have been a blacksmith's\n"
            "workshop." } },
        { { "Town Gate", "gate", "", conn },
          { "Boarded House", "house", "", diag_U_conn },
          { "Ruined Smithy", "smithy", "", diag_D_conn },
          { "Street Stall", "stall", "", diag_D_conn },
          { "Back Alley", "alley", "", diag_U_conn } }
    };

    g.rooms["house"] = {
        "Boarded House", 0, 14, boarded_house_cell,
        {
          // already took the key
          { "gate_key", "",
            "\nThe man is still there. A breeze blows through the once stagnant house\n"
            "via the opening you made." },
          // has the hammer: break in, take the key
          { "hammer", "",
            "\nYou search the boarded houses and come across one that, when you peek\n"
            "through the slats covering a window, you see a long dead man holding a\n"
            "shiny metallic key.\n"
            "Using your hammer you break the wooden planks blocking your way.\n"
            "You climb inside and see that the room is in a state of decay.\n"
            "You hold your breath and grab the key, leaving the house.\n"
            "\"Wonder what this goes to.\"",
            "gate_key" },
          // no hammer yet
          { "", "",
            "\nYou search the boarded houses and come across one that, when you peek\n"
            "through the slats covering a window, you see a long dead man holding a\n"
            "shiny metallic key.\n"
            "The wood may be weakened but it's still too sturdy for your muscles\n"
            "alone." }
        },
        { { "Main Street", "main_street", "", diag_U_conn } }
    };

    g.rooms["smithy"] = {
        "Ruined Smithy", 4, 14, ruined_smithy_cell,
        {
          // already took the hammer
          { "hammer", "",
            "\nThere is nothing of value left here." },
          // first visit: pick up the hammer
          { "", "",
            "\nThe smithy is naught but a pile of rubble.\n"
            "You search the ruins for anything that might help and happen across a\n"
            "hammer. Though the handle seems weak it may have a few uses left.\n"
            "You bring it with you.",
            "hammer" }
        },
        { { "Main Street", "main_street", "", diag_D_conn } }       // was diag_U_conn: from the smithy the line runs up-left, which is a "\"
    };

    g.rooms["gate"] = {
        "Town Gate", 2, 14, town_gate_cell,                          // was col 16, which is off the edge of the grid
        {
          // has the key (so already has the hammer too)
          { "gate_key", "",
            "\nAt the end of the main street you see a gate with a lock on it.\n"
            "There is another one of those... things, seemingly standing guard.\n"
            "\"Can't sneak around that one.\"\n"
            "Using your hammer you confront it and with a swift blow to the skull\n"
            "it's out. It lies on the ground unmoving.\n"
            "You use the key and miraculously it turns freely, opening the lock and\n"
            "allowing you to push open the gate." },
          // locked
          { "", "",
            "\nAt the end of the main street you see a gate with a lock on it.\n"
            "There is another one of those... things, seemingly standing guard.\n"
            "\"Can't sneak around that one.\"" }
        },
        { { "Woodlands", "woods", "gate_key", nullptr },     // needs gate_key to move past the gate
          { "Main Street", "main_street", "", conn } }
    };

    //Second Area
    g.rooms["woods"] = {
        "Woodlands", 2, 0, woodlands_cell,
        { { "", "",
            "\nYou are outside of the town once again, now on the other side.\n"
            "There are lots of trees but they are spread out.\n"
            "There's a well traveled road that seems to be the main inlet and outlet\n"
            "of the town's traffic. Possibly a trade route.\n"
            "Off to the side there's a more subtle path made by foot traffic." } },
        { { "Beaten Path", "beaten", "", diag_U_conn },
          { "Trade Path", "trade", "", diag_D_conn } }
    };

    g.rooms["beaten"] = {
        "Beaten Path", 0, 2, beaten_path_cell,
        { { "", "",
            "\nThe path weaves around the trees and brush. Most is overgrown but the\n"
            "path is very intuitive.\n"
            "It was made over years of walking, no wonder it would take the path of\n"
            "least resistance." } },
        { { "Rundown Shack", "shack", "", conn },
          { "Woodlands", "woods", "", diag_U_conn } }
    };

    g.rooms["shack"] = {
        "Rundown Shack", 0, 4, rundown_shack_cell,
        {
          // already took the machete
          { "machete", "",
            "\nTheir last stand must've been glorious." },
          // first visit: pick up the machete
          { "", "",
            "\nThe small path you followed led to an old shack with makeshift\n"
            "doomsday territory defenses. Wooden stakes jutting out of the ground and\n"
            "barbed wire to ensure nothing gets in.\n"
            "That was long ago now. Branches from nearby trees have made a small\n"
            "path for you to slip through.\n"
            "On the porch of the shack is a skeleton clutching a machete surrounded\n"
            "by those off-putting people. You can see now those are indeed people,\n"
            "or at least were.\n"
            "You take the machete for yourself. It has served its purpose here.",
            "machete" }
        },
        { { "Beaten Path", "beaten", "", conn } }
    };

    g.rooms["trade"] = {
        "Trade Path", 4, 2, trade_path_cell,
        { { "", "",
            "\nThe path before you is a wide dirt path.\n"
            "Overgrown carriages with their now skeletonized drivers still attached\n"
            "by their harnesses are strewn about.\n"
            "One still seems to be alive.\n"
            "This road seems to continue into a deeper part of the forest." } },
        { { "Dense Forest", "forest", "", conn },
          { "Merchant Wagon", "merchant", "", diag_U_conn },
          { "Woodlands", "woods", "", diag_D_conn } }
    };

    g.rooms["merchant"] = {
        "Merchant Wagon", 2, 4, merchant_wagon_cell,
        {
          // already have the wagon
          { "wagon", "",
            "\nYou made a friend here." },
          // has the machete: take the wagon
          { "machete", "",
            "\nYou move over to the carriage with a somehow still alive horse.\n"
            "Though weak he is able to stand. His human wasn't so lucky, they became\n"
            "one of them.\n"
            "You sneak up on them and cut them down with your machete.\n"
            "Most of the apples the merchant had with them have gone bad but a\n"
            "select few are still edible.\n"
            "You take a moment and split them with the horse.\n"
            "He is loyal to you now.",
            "wagon" },
          // no weapon yet
          { "", "",
            "\nYou move over to the carriage with a somehow still alive horse.\n"
            "Though weak he is able to stand. His human wasn't so lucky, they became\n"
            "one of them.\n"
            "If you had a weapon you could eliminate the afflicted and use the\n"
            "carriage for yourself." }
        },
        { { "Trade Path", "trade", "", diag_U_conn } }
    };

    g.rooms["forest"] = {
        "Dense Forest", 4, 4, dense_forest_cell,
        { { "", "",
            "\nThe road continues for a while.\n"
            "The trees grow more tightly packed here almost making a wall.\n"
            "Up ahead nature seems to have regained control." } },
        { { "Overgrown Brush", "overgrown", "", conn },
          { "Trade Path", "trade", "", conn } }
    };

    g.rooms["overgrown"] = {
        "Overgrown Brush", 4, 6, overgrown_brush_cell,
        {
          // machete AND wagon: ride straight through
          { "wagon", "",
            "\nBushes have dominated the road for a good while.\n"
            "Too thick to walk through and you hear guttural sounds coming from the\n"
            "trees. You feel eyes piercing your psyche and wouldn't dare to confront\n"
            "them.\n"
            "Luckily you don't have to, and clear the way with your machete.\n"
            "You get on your carriage and ride the rest of the way through.\n"
            "There are more of those husks of a human but you are protected inside\n"
            "and they care not for the horse." },
          // machete, no wagon: cut through on foot
          { "machete", "",
            "\nBushes have dominated the road for a good while.\n"
            "Too thick to walk through and you hear guttural sounds coming from the\n"
            "trees. You feel eyes piercing your psyche and wouldn't dare to confront\n"
            "them.\n"
            "Luckily you don't have to, and clear the way with your machete." },
          // no machete
          { "", "",
            "\nBushes have dominated the road for a good while.\n"
            "Too thick to walk through and you hear guttural sounds coming from the\n"
            "trees. You feel eyes piercing your psyche and wouldn't dare to confront\n"
            "them.\n"
            "Going around isn't an option, you'll have to cut through the brush\n"
            "somehow." }
        },
        { { "Dense Forest", "forest", "", conn },
          { "Path", "path_1", "machete", conn, "wagon" },                 // machete, NO wagon -> the path
          { "Journey's End", "journey", "wagon", final_stretch } }        // wagon (implies machete) -> straight to the end
    };

    g.rooms["path_1"] = {
        "Path", 4, 8, path_cell,
        { { "", "",
            "\nYou walk down the road and spot another of those afflicted.\n"
            "Behind them in the trees you see the embers of a fire.\n"
            "Maybe someone else is hiding." } },
        { { "Path", "path_2", "", conn },
          { "Dead Traveller", "traveler", "", diag_U_conn, "wagon" },    // invisible to a player with the wagon
          { "Overgrown Brush", "overgrown", "", conn } }
    };

    g.rooms["traveler"] = {                                              // id and name were swapped before
        "Dead Traveller", 2, 10, dead_traveller_cell,
        {
          // first visit: third piece of lore
          { "", "lore3",
            "\nYou sneak by the infected person and reach the flicker of light you\n"
            "saw. When you get there you see a small campsite.\n"
            "Fire dying out.\n"
            "The person residing here is dead but still warm.\n"
            "You just missed him.\n"
            "In his hands is a note. It says...\n\n"
            "I never should've left that cathedral. I'm low on water and can't catch\n"
            "any animals to eat. I am too weak to return and can't bear to bring\n"
            "myself to face that man.\n"
            "I left him to die. I wonder if he woke up.\n"
            "I wonder what he'll do if he does.\n"
            "No point in worrying. I doubt I'll make it through the night.",
            "lore3" },
          // later visits
          { "", "",
            "\nThe campsite is silent. The fire has burned down to ash and the\n"
            "traveller lies where you found him." }
        },
        { { "Path", "path_1", "", diag_U_conn } }
    };

    g.rooms["path_2"] = {
        "Path", 4, 10, path_cell,
        { { "", "",
            "\nFurther down the road you see two of those things.\n"
            "They've seen you and have started charging.\n"
            "Machete in hand, you make quick work of them using their own speed\n"
            "against them. You don't even have to swing hard, they slice themselves." } },
        { { "Path", "path_1", "", conn },
          { "Journey's End", "journey", "", conn } }
    };

    g.rooms["journey"] = {
        "Journey's End", 4, 12, journeys_end_cell,
        {
          // all three notes found
          { "all_lore", "",
            "\nAn hour has passed and you haven't seen any more of those \"humans\".\n"
            "You seem to be safe now.\n"
            "You've reached the end but can't shake the feeling of wanting to turn\n"
            "back. You feel there's still something you're missing." },
          { "", "",
            "\nAn hour has passed and you haven't seen any more of those \"humans\".\n"
            "You seem to be safe now.\n"
            "You continue on your way not knowing where the road will take you.\n"
            "It matters not, you'd rather go anywhere but here.\n"
            "Still something is eating away at you wondering what happened.\n"
            "You push it aside and push on." }
        },
        // Without all_lore both exits are hidden, so the game ends after the text.
        { { "Cathedral Back Room", "back_room", "all_lore", nullptr },
          { "Walk on and leave this place", "end", "all_lore", nullptr } }
    };

    g.rooms["cellar"] = {
        "Cathedral Cellar", 4, 2, cathedral_cellar_cell,
        { { "", "",
            "\nYou open the cellar door in the floor and head inside.\n"
            "Almost no light reaches inside but after stumbling around a bit you\n"
            "find a candle to light.\n"
            "There is a table and a chair.\n"
            "Crumbs of bread on the floor.\n"
            "They aren't moldy.\n"
            "On the table is a hastily scribbled note with a messiness that only\n"
            "comes from frustration.\n"
            "It reads...\n\n"
            "I have waited here too long keeping this man safe. I don't even\n"
            "remember why I promised to in the first place.\n"
            "The supply runs are becoming more dangerous, those beasts are all\n"
            "around the town. Even if I make it past them I've exhausted the place\n"
            "of its resources.\n"
            "There is no more food to be scavenged and I need to survive. I'm making\n"
            "a break for it tomorrow, I can't stand it anymore. I think I have a\n"
            "shot.\n"
            "I frankly do not care if the man wakes up anymore. I doubt he'll make\n"
            "it very long, the beasts have started to venture closer to the\n"
            "cathedral. They'll find him eventually.\n"
            "I won't think of it too hard, I must get out of here." } },
        { }      // nowhere else to go: end of game
    };
}

// ---------- helpers ----------
bool contains(const vector<string>& v, const string& s)
{
    return find(v.begin(), v.end(), s) != v.end();
}

// true if the player has every "needs" flag and none of the "forbids" flag
bool conditionsMet(const Game& g, const string& needs, const string& forbids)
{
    return (needs.empty() || g.flags.count(needs)) && (forbids.empty() || !g.flags.count(forbids));
}

// ---------- game logic ----------
// Works out which story variant applies and hands over any item / note it gives.
// Returns the text instead of printing it, so main can show it after the map.
string describe(Game& g)
{
    const Room& r = g.rooms.at(g.current);
    string out = "\n\n" + r.name + "\n___________________________________";

    for (const Variant& v : r.story)
    {
        if (conditionsMet(g, v.needs, v.forbids))
        {
            out += v.text + "\n";                            // first match wins
            if (!v.gives.empty()) g.flags.insert(v.gives);
            break;
        }
    }

    // the three notes together unlock the cellar
    if (g.flags.count("lore1") && g.flags.count("lore2") && g.flags.count("lore3"))
        g.flags.insert("all_lore");

    return out;
}

vector<const Exit*> availableExits(const Game& g)
{
    vector<const Exit*> out;
    for (const Exit& e : g.rooms.at(g.current).exits)
        if (conditionsMet(g, e.needs, e.forbids))
            out.push_back(&e);
    return out;
}

string enterRoom(Game& g, const string& id)       // returns the room's text; main prints it after the map
{
    // Crossing into a new area (or coming back at the very end) starts a fresh map
    if (id == "woods" && g.current == "gate")
    {
        g.discovered.clear();
        g.spotted.clear();
    }
    else if (id == "back_room" && g.current == "journey")
    {
        g.discovered = { "cellar" };       // the map shows only the back room and the cellar
        g.spotted.clear();
    }

    g.current = id;
    string text = describe(g);             // describe first so first-visit text can show
    g.flags.insert("seen_" + id);          // then mark the room as seen
    if (!contains(g.discovered, id))
        g.discovered.push_back(id);

    // doorways you can see from here show up on the map as ??? until you walk through them
    for (const Exit& e : g.rooms.at(id).exits)
        if (e.link && conditionsMet(g, e.needs, e.forbids) && g.rooms.count(e.target) &&
            !contains(g.discovered, e.target) && !contains(g.spotted, e.target))
            g.spotted.push_back(e.target);

    return text;
}

// ---------- the map, built from discovered rooms ----------
const int GRID_R = 7, GRID_C = 15;
const int WRAP_COL = 7;

// 25 x "_ " = exactly 50 characters, printed just above the map 
// EDIT: I doubled it because i thought 50 would be long enough. its not
const string MAP_DIVIDER = "_ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ ";     // columns 0-6 draw on the top level, columns 7 and up wrap onto a second level

// true if anything other than blank filler sits in this row between columns c0 and c1-1
bool rowHasContent(const string* (&grid)[GRID_R][GRID_C], int r, int c0, int c1)
{
    for (int c = c0; c < c1; c++)
        if (grid[r][c] != bln && grid[r][c] != bln_conn)
            return true;
    return false;
}

bool bandHasContent(const string* (&grid)[GRID_R][GRID_C], int c0, int c1)
{
    for (int r = 0; r < GRID_R; r++)
        if (rowHasContent(grid, r, c0, c1))
            return true;
    return false;
}

// prints columns c0..c1-1, skipping empty rows at the top and bottom so the level stays short
void printBand(const string* (&grid)[GRID_R][GRID_C], int c0, int c1)
{
    int first = -1, last = -1;
    for (int r = 0; r < GRID_R; r++)
        if (rowHasContent(grid, r, c0, c1))
        {
            if (first < 0) first = r;
            last = r;
        }

    for (int r = first; r <= last; r++)
        for (int line = 0; line < 4; line++)
        {
            for (int c = c0; c < c1; c++)
                cout << grid[r][c][line];
            cout << "\n";
        }
}

void drawMap(const Game& g)
{
    const string* grid[GRID_R][GRID_C];
    for (int r = 0; r < GRID_R; r++)
        for (int c = 0; c < GRID_C; c++)
            grid[r][c] = (c % 2 == 0) ? bln : bln_conn;   // even cols = rooms, odd = links

    // rooms: spotted ones are ???, visited ones are named (drawn second so they win)
    for (const string& id : g.spotted)
    {
        const Room& room = g.rooms.at(id);
        grid[room.row][room.col] = unknown_cell;
    }
    for (const string& id : g.discovered)
    {
        const Room& room = g.rooms.at(id);
        grid[room.row][room.col] = room.cell;
    }

    // connectors: from every visited room to any room that is on the map
    for (const string& id : g.discovered)
    {
        const Room& room = g.rooms.at(id);
        for (const Exit& e : room.exits)
        {
            if (!e.link || !conditionsMet(g, e.needs, e.forbids)) continue;
            if (!contains(g.discovered, e.target) && !contains(g.spotted, e.target)) continue;

            const Room& other = g.rooms.at(e.target);
            if (e.link == final_stretch)
            {
                // the long road fills every slot between the two rooms (rooms on even cols, links on odd)
                for (int c = min(room.col, other.col) + 1; c < max(room.col, other.col); c++)
                    grid[room.row][c] = (c % 2 == 0) ? final_stretch : conn;
            }
            else
                grid[(room.row + other.row) / 2][(room.col + other.col) / 2] = e.link;
        }
    }

    // top level = columns before WRAP_COL, second level = the rest.
    // The second level only appears once something has been placed on it.
    bool top     = bandHasContent(grid, 0, WRAP_COL);
    bool wrapped = bandHasContent(grid, WRAP_COL, GRID_C);

    cout << MAP_DIVIDER << "\n";
    if (top)             printBand(grid, 0, WRAP_COL);
    if (top && wrapped)  cout << "\n";
    if (wrapped)         printBand(grid, WRAP_COL, GRID_C);
}

int askChoice(int max)       // returns 1..max, or 0 to quit
{
    while (true)
    {
        cout << ">> ";
        string line;
        if (!getline(cin, line) || line == "q") return 0;
        try { int n = stoi(line); if (n >= 1 && n <= max) return n; }
        catch (...) {}
        cout << "Can't go there. Try again (or q to quit).\n";
    }
}

int main()
{
    Game g;
    buildWorld(g);
    string text = enterRoom(g, "back_room");   // the game starts where you wake up

    while (true)
    {
        drawMap(g);
        cout << text;                       // room text comes after the map, like the original
        vector<const Exit*> exits = availableExits(g);
        if (exits.empty()) break;          // nowhere left to go: the story is over

        cout << "_____________\n";
        for (size_t i = 0; i < exits.size(); i++)
            cout << i + 1 << ". " << exits[i]->label << "\n";

        int choice = askChoice((int)exits.size());
        if (choice == 0) break;
        if (exits[choice - 1]->target == "end") break;     // "leave this place"
        cout << "\n\n\n";
        text = enterRoom(g, exits[choice - 1]->target);
    }

    cout << "\n";
    return 0;
}
