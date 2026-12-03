RAIInet sequence tests

Run from the tests folder after building (make in the repo root):

    cd tests
    ../raiinet -link1 links1.txt -link2 links2.txt < movement.txt

Every test uses links1.txt and links2.txt and the default abilities
(LFDSP: 1 Link Boost, 2 Firewall, 3 Download, 4 Scan, 5 Polarize),
except win.txt, which needs -ability1 FFLDS.

Starting board:
    links1.txt  a:V1 b:D4 c:V3 d:V2 e:D3 f:V4 g:D2 h:D1   (top)
    links2.txt  A:D1 B:D2 C:D3 D:D4 E:V1 F:V2 G:V3 H:V4   (bottom)

The last "Downloaded:" lines printed are Player 1's, then Player 2's.

Test             What it checks                                   Expected
---------------  -----------------------------------------------  --------------------------------------
movement.txt     not your link, own edge, side edge, onto own     6x "Illegal move"; no downloads
                 link, onto own server port (both players)
battle.txt       P2's D (D4) attacks P1's d (V2): higher wins     P2: 0D, 1V; d and D revealed
tie.txt          P2's C (D3) attacks P1's c (V3): tie goes to     P2: 0D, 1V
                 the attacker
serverport.txt   P1's e (D3) enters P2's server port; then P1     P2: 1D, 0V; last move "Illegal move"
                 tries to enter its own port
edge.txt         P1's a walks off the bottom edge                 P1: 0D, 1V
firewall.txt     bad squares (link, port, off board, link given), 4x "can't be used", then 1 more (second
                 second ability in one turn, square that already  ability in a turn), then 1 more (square
                 has a firewall; P2's virus E steps on P1's m;    already has a firewall);
                 P1's virus d steps on P2's w                     P1: 0D, 1V and P2: 0D, 1V
linkboost.txt    can't boost opponent's link; boosted a moves 2   1x "can't be used"; P1: 0D, 1V
                 squares and jumps off the edge from row 6
download.txt     can't download own link; download C (D3)         1x "can't be used"; P1: 1D, 0V
scan.txt         can't scan own link; scan E                      1x "can't be used"; P1 sees E: V1
polarize.txt     flip own a from V1 to D1                         P1's list shows a: D1
invalid.txt      misspelled command, bad direction, bad link,     one error message per line; game keeps
                 missing words, bad ability ID, extra words       going
win.txt          P2's viruses walk onto P1's firewalls until P2   "Player 1 wins!"
(-ability1 FFLDS) has downloaded 4 viruses
