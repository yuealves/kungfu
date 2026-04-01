#include <boost/python.hpp>

void bindJournalPython();

BOOST_PYTHON_MODULE(libjournal)
{
    bindJournalPython();
}
