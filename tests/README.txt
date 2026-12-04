RAIInet sequence tests

Each test is NAME.in (commands, also usable with the sequence command),
NAME.args (command-line arguments) and NAME.out (expected output).
suite.txt lists every test. Build first (make in the repo root), then run
from this folder:

    cd tests
    ../tools/runSuite suite.txt ../raiinet     (school server, course script)
    ./runTests.sh ../raiinet                   (any machine, same files)

To run one test by hand:

    ../raiinet $(cat battle.args) < battle.in

There is no reference program, so every NAME.out was produced by our own
program and then checked by hand against the "Expected" column below.
After a change that is meant to alter the output, check the new output by
hand, then rewrite the .out files with:

    ./runTests.sh ../raiinet produce

Every test uses links1.txt and links2.txt. The default abilities are
LFDSP (1 Link Boost, 2 Firewall, 3 Download, 4 Scan, 5 Polarize);
tests that use other cards say so in their .args file.

Starting board:
    links1.txt  a:V1 b:D4 c:V3 d:V2 e:D3 f:V4 g:D2 h:D1   (top)
    links2.txt  A:D1 B:D2 C:D3 D:D4 E:V1 F:V2 G:V3 H:V4   (bottom)

The last "Downloaded:" lines printed are Player 1's, then Player 2's.

Movement, battles, downloads
Test           What it checks                                   Expected
-------------  -----------------------------------------------  --------------------------------------
movement       not your link, own edge, side edge, onto own     6x "Illegal move"; no downloads
               link, onto own server port (both players)
battle         P2's D (D4) attacks P1's d (V2): higher wins     P2: 0D, 1V; d and D revealed
tie            P2's C (D3) attacks P1's c (V3): tie goes to     P2: 0D, 1V
               the attacker
attackerloses  P2's E (V1) attacks P1's e (D3) and loses        P1: 0D, 1V; E revealed as V1
serverport     P1's e (D3) enters P2's server port; then P1     P2: 1D, 0V; last move "Illegal move"
               tries to enter its own port
serverport2    P2's D (D4) enters P1's server port              P1: 1D, 0V
edge           P1's a walks off the bottom edge                 P1: 0D, 1V
edge2          P2's H walks off the top edge                    P2: 0D, 1V

Abilities
Test           What it checks                                   Expected
-------------  -----------------------------------------------  --------------------------------------
firewall       bad squares (link, port, off board, link given), 4x "can't be used", then 1 more (second
               second ability in one turn, square that already  ability in a turn), then 1 more (square
               has a firewall; P2's virus E steps on P1's m;    already has a firewall);
               P1's virus d steps on P2's w                     P1: 0D, 1V and P2: 0D, 1V
firewall2      own link e sits on own firewall; P2's data D     e not affected; D revealed as D4 but
(FFLDS)        passes P1's firewall; P2's virus E attacks e on  stays; E downloaded by P2 before any
               P1's firewall                                    battle: P2: 0D, 1V
firewall3      P2's data D attacks P1's d standing on P1's      D only revealed, then the battle
               firewall                                         happens: P2: 0D, 1V
linkboost      can't boost opponent's link; boosted a moves 2   1x "can't be used"; P1: 0D, 1V
               squares and jumps off the edge from row 6
linkboost2     boosted a can't land on own c, go off the side,  3x "Illegal move"; d lands at row 1
(LLFDS)        or go off own edge; boosted d jumps over e;      col 5; P1: 0D, 1V
               boosted a jumps over A, then off the far edge
linkboost3     boosted d lands on D (battle); boosted e jumps   P2: 1D, 1V (d lost the battle, e
(LLFDS)        over E and lands on P2's server port             entered P2's port)
download       can't download own link; download C (D3)         1x "can't be used"; P1: 1D, 0V
scan           can't scan own link; scan E                      1x "can't be used"; P1 sees E: V1
polarize       flip own a from V1 to D1                         P1's list shows a: D1
polarize2      flip P2's E from V1 to D1                        P2's list shows E: D1
abilityonce    Scan reused on a later turn; abilities shows     1x "can't be used"; "4: Scan (used)",
               used cards                                       "5: Polarize (used)"; Abilities: 3
hide           can't hide an unrevealed own link, an opponent's 3x "can't be used"; P2 sees a: V1
(HHLFD)        link, or a downloaded link; P2 scans a, P1       after the scan, a: ? after the hide
               hides it
ice            can't ice own link; iced E can't move on P2's    1x "can't be used"; 2x "Illegal move";
(IILFD)        next turn, then thaws; P1 ices E and attacks it  P1: 0D, 1V
               in the same turn
teleport       refused: opponent's link, server port, occupied  7x "can't be used"; a at row 4 col 3,
(TTLFD, P2     square, off board, no square, frozen link (P2    b at row 3 col 0
IFLDS)         iced it), firewall square; a and b teleport
downloadedtarget  polarize/scan/download a link that has been   4x "can't be used"
               downloaded
abilityargs    ability with no ID, ID 0, 6, x, missing or bad   one error per line; no card used
               square, too many numbers; Download with no link

Commands
Test           What it checks                                   Expected
-------------  -----------------------------------------------  --------------------------------------
invalid        misspelled command, bad direction, bad link,     one error message per line; game keeps
               missing words, bad ability ID, extra words       going
sequence       missing sequence file, then seqmoves.txt runs    "Can't open sequence file"; a and A
                                                                each moved one square

Winning and losing
Test           What it checks                                   Expected
-------------  -----------------------------------------------  --------------------------------------
win            P2's viruses walk onto P1's firewalls until P2   "Player 1 wins!"
(FFLDS)        has downloaded 4 viruses
p1wins         P1 battles B, C (tie), A and walks b off the     P1: 4D, 0V; "Player 1 wins!"; nothing
               edge; then more commands; no quit (end of file)  printed after it
p1loses        P2's E, F, G lose battles; P1 downloads H        P1: 0D, 4V; "Player 2 wins!"
p2wins         P2 downloads b, captures e and g, walks D off    P2: 4D, 0V; "Player 2 wins!"
(DLFSP for P2) the top edge

Graphics can't be checked by these tests (they only compare text output).
Check the window by hand: run ../raiinet -graphics $(cat NAME.args), type
"sequence NAME.in" (the game quits at its last line), or type moves yourself.
