#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];
int n = 0;

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(name, candidates[i]) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    for (int i = 0; i <= candidate_count; i++)
    {
        int j = ranks[i];
        for (int k=i; k < (candidate_count - 1); k++)
        {
            int l = ranks[k+1];
            preferences[j][l]++;
        }
    }

    return;
}


// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    pair_count = 0;
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            if (preferences[i][j] != 0)
            {
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count ++;
            }
        }
    }
    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{
    #define T1 0
    #define T2 1
    typedef struct
    {
        int win;
        int lose;
    } temp;

    temp temporal[2];
    int org_count = pair_count - 1;

    do
    {
        int min_votes = MAX;
        int min_place = 0;

        for (int i = 0; i <= org_count; i++)
        {
            if (preferences[pairs[i].winner][pairs[i].loser] < min_votes)
            {
                min_votes = preferences[pairs[i].winner][pairs[i].loser];
                min_place = i;
            }
        }

        temporal[T1].win = pairs[min_place].winner;
        temporal[T1].lose = pairs[min_place].loser;

        temporal[T2].win = pairs[org_count].winner;
        temporal[T2].lose = pairs[org_count].loser;

        pairs[org_count].winner = temporal[T1].win;
        pairs[org_count].loser = temporal[T1].lose;

        pairs[min_place].winner = temporal[T2].win;
        pairs[min_place].loser = temporal[T2].lose;

        org_count --;
    }while (org_count != 0);

    return;
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    #define OVERMAX 10
    //Declare and initialize arrangement that will tell which candidate has an arrow pointing at them
    bool cycle_finder[candidate_count - 1];
    for (int i = 0; i < candidate_count; i++)
    {
        cycle_finder[i] = false;
    }

    int loser_count = 0;
    int source_candidate = OVERMAX;

    for (int i = 0; i < pair_count; i++)
    {

        //If there is only one candidate left without arrow pointing at him/her, determine which candidate it is
        if (loser_count == (candidate_count - 1))
        {
            for (int j = 0; j < candidate_count; j++)
            {
                if (cycle_finder[j] == false)
                {
                    source_candidate = j;
                }
            }
        }

        //Decide if it is going to lock the pair or not depending on if the pair to lock will generate a cycle
        if (source_candidate == OVERMAX)
        {
            locked[pairs[i].winner][pairs[i].loser] = true;
            cycle_finder[pairs[i].loser] = true;
            loser_count ++;
        }
        else if (source_candidate != pairs[i].loser)
        {
            locked[pairs[i].winner][pairs[i].loser] = true;
            cycle_finder[pairs[i].loser] = true;
            loser_count ++;
        }

    }


    // TODO
    return;
}

// Print the winner of the election
void print_winner(void)
{
    bool is_loser[candidate_count - 1];
    for (int i = 0; i < candidate_count; i++)
    {
        is_loser[i] = false;
    }
    int source = OVERMAX;

    for (int i = 0; i < pair_count; i++)
    {
        for (int j = 0; j < pair_count; j++)
        {
            if (locked[i][j] == true)
            {
                is_loser[j] = true;
            }
        }
    }

    for (int i = 0; i < candidate_count; i++)
    {
        if (is_loser[i] == false)
        {
            source = i;
        }
    }

    printf ("winner: %s\n", candidates[source]);

    // TODO
    return;
}
