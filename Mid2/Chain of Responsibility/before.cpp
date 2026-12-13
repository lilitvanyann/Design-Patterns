void approveExpense(double amount) {
    if (amount <= 1000)      std::cout << "TeamLead approved\n";
    else if (amount <= 5000) std::cout << "Manager approved\n";
    else if (amount <= 20000) std::cout << "Director approved\n";
    else                     std::cout << "Rejected\n";
}
