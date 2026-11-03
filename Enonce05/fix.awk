/^#include "Event.h"/ {
  print
  print "#include \"TimeException.h\""
  print "#include \"TimingException.h\""
  next
}
/^  \/\/ \.\.\.$/ {
  n++
  if (n % 2 == 1) { print "  try"; next }
  if (n == 22) {
    print "  catch (const TimeException& e)"
    print "  {"
    print "    cout << \"Erreur de temps : \" << e.getMessage() << \" (code \" << e.getCode() << \")\" << endl;"
    print "  }"
    print "  catch (const TimingException& e)"
    print "  {"
    print "    cout << \"Erreur de timing : \" << e.getMessage() << \" (code \" << e.getCode() << \")\" << endl;"
    print "  }"
  }
  else if (n == 20) {
    print "  catch (const TimingException& e)"
    print "  {"
    print "    cout << \"Erreur : \" << e.getMessage() << \" (code \" << e.getCode() << \")\" << endl;"
    print "  }"
  }
  else {
    print "  catch (const TimeException& e)"
    print "  {"
    print "    cout << \"Erreur : \" << e.getMessage() << \" (code \" << e.getCode() << \")\" << endl;"
    print "  }"
  }
  next
}
{ print }
