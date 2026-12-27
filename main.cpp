#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;
class Customer
{
private:
    int customerID;
    string name;
    string contact_details;

public:
    Customer(int id, string name, string contact)
    {
        if (id <= 0)
        {
            cout << "Invalid customer id." << endl;
            this->customerID = 0;
        }
        else
        {
            this->customerID = id;
        }
        if (name.empty())
        {
            cout << "Invalid customer name." << endl;
            this->name = "Invalid";
        }
        else
        {
            this->name = name;
        }
        if (contact.empty())
        {
            cout << "Invalid customer contact details." << endl;
            this->contact_details = "Invalid";
        }
        else
        {
            this->contact_details = contact;
        }
    }
    int getID() const
    {
        return customerID;
    }
    string getName() const
    {
        return name;
    }
    string getContactDetail() const
    {
        return contact_details;
    }
    void displayCustomer() const
    {
        cout << "Customer ID: " << customerID
             << "\nCustomer name: " << name
             << "\nCustomer contact details: " << contact_details
             << endl;
    }
};
class Policy
{
protected:
    int policyNumber;
    int customerID;
    double coverageAmount;
    double premium;
    bool active;

public:
    Policy(int policyNO, int cus_id, double coverage)
    {
        if (policyNO <= 0)
        {
            cout << "Invalid policy number." << endl;
            return;
        }
        else
        {
            this->policyNumber = policyNO;
        }

        this->customerID = cus_id;
        this->coverageAmount = coverage;
        this->premium = 0;
        this->active = true;
    }
    int getPolicyNumber() const
    {
        return policyNumber;
    }
    int getCustomerID() const
    {
        return customerID;
    }
    double getCoverageAmount() const
    {
        return coverageAmount;
    }
    double getPremium() const
    {
        return premium;
    }
    bool isActive() const
    {
        return active;
    }
    void deactivatePolicy()
    {
        active = false;
    }
    virtual void calculatePremium() = 0;
    virtual void displayPolicy()
    {
        cout << "Policy Number: " << policyNumber
             << "\nCustomer ID: " << customerID
             << "\nCoverage Amount: " << coverageAmount
             << "\nPremium: " << premium
             << "\nStatus: "
             << (active ? "Active" : "Inactive")
             << endl;
    }
    virtual ~Policy() {};
};
class LifePolicy : public Policy
{
private:
    int age;

public:
    LifePolicy(int pNo, int cID, double coverage, int a)
        : Policy(pNo, cID, coverage)
    {
        this->age = a;
        calculatePremium();
    }
    void calculatePremium() override
    {
        premium = coverageAmount * 0.02;

        if (age > 50)
        {
            premium += coverageAmount * 0.01;
        }
    }
    void displayPolicy() override
    {
        cout << "Life Insurance Policy" << endl;

        Policy::displayPolicy();

        cout << "Age: " << age << endl;
    }
};
class VehiclePolicy : public Policy
{
private:
    double vehicleValue;

public:
    VehiclePolicy(int pNo, int cID, double coverage, double vValue)
        : Policy(pNo, cID, coverage)
    {
        this->vehicleValue = vValue;
        calculatePremium();
    }

    void calculatePremium() override
    {
        premium = vehicleValue * 0.03;
    }

    void displayPolicy() override
    {
        cout << "Vehicle Insurance Policy" << endl;
        Policy::displayPolicy();
        cout << "Vehicle value: " << vehicleValue << endl;
    }
};
class Claim
{
private:
    int claimID;
    int PolicyID;
    double requestAmount;
    string status;

public:
    Claim(int claimid, int policyid, double amount)
    {
        if (claimid <= 0)
        {
            cout << "Invalid claim ID." << endl;
            return;
        }
        else
        {
            this->claimID = claimid;
        }
        this->PolicyID = policyid;
        this->requestAmount = amount;
        this->status = "Pending";
    }
    int getClaimID() const
    {
        return claimID;
    }
    int getPolicyID() const
    {
        return PolicyID;
    }
    double getRequestedAmount() const
    {
        return requestAmount;
    }
    string getStatus() const
    {
        return status;
    }
    void summitClaim()
    {
        cout << "Claim submited successfully " << endl;
        cout << "Claim status: " << status << endl;
    }
    void approveClaim()
    {
        if (status == "Pending")
        {
            status = "Approved";
            cout << "Claim approved successfully." << endl;
        }
        else
        {
            cout << "Claim already processed." << endl;
        }
    }
    void rejectClaim()
    {
        if (status == "Pending")
        {
            status = "Rejected";
            cout << "Claim rejected successfully." << endl;
        }
        else
        {
            cout << "Claim already processed." << endl;
        }
    }
    void displayClaim()
    {
        cout << "\nClaim Information" << endl;
        cout << "Claim ID: " << claimID << endl;
        cout << "Policy Number: " << PolicyID << endl;
        cout << "Requested Amount: " << requestAmount << endl;
        cout << "Status: " << status << endl;
    }
};
class InsuranceCompany
{
private:
    vector<Customer> customers;
    vector<Policy *> policies;
    vector<Claim> claims;

public:
    void registerCustomer(int id, string name, string contact)
    {
        if (id <= 0 || name.empty() || contact.empty())
        {
            cout << "Invalid customer information." << endl;
            return;
        }
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].getID() == id)
            {
                cout << "Customer already exists." << endl;
                return;
            }
        }
        customers.push_back(Customer(id, name, contact));
        cout << "Customer registered successfully." << endl;
    }
    void issueLifePolicy(int policyNO, int cus_id, double coverage, int age)
    {
        bool found = false;
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].getID() == cus_id)
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            cout << "Customer does not exist." << endl;
            return;
        }
        for (int i = 0; i < policies.size(); i++)
        {
            if (policies[i]->getPolicyNumber() == policyNO)
            {
                cout << "Policy number already exists." << endl;
                return;
            }
        }
        if (coverage <= 0 || age <= 0)
        {
            cout << "Invalid coverage amount and age." << endl;
            return;
        }
        policies.push_back(new LifePolicy(policyNO, cus_id, coverage, age));
        cout << "Life policy issued successfully." << endl;
    }
    void issueVehiclePolicy(int policyNO, int cus_id, double coverage, double vValue)
    {
        bool found = false;
        for (int i = 0; i < customers.size(); i++)
        {
            if (customers[i].getID() == cus_id)
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            cout << "Customer does not exist." << endl;
            return;
        }
        for (int i = 0; i < policies.size(); i++)
        {
            if (policies[i]->getPolicyNumber() == policyNO)
            {
                cout << "Policy number already exists." << endl;
                return;
            }
        }
        if (coverage <= 0 || vValue <= 0)
        {
            cout << "Invalid coverage amount and vehicle value." << endl;
            return;
        }
        policies.push_back(new VehiclePolicy(policyNO, cus_id, coverage, vValue));
        cout << "Vehicle policy issued successfully." << endl;
    }
    void submitClaim(int claimID, int PolicyID, double amount)
    {
        for (int i = 0; i < claims.size(); i++)
        {
            if (claims[i].getClaimID() == claimID)
            {
                cout << "Claim ID already exists." << endl;
                return;
            }
        }
        if (amount <= 0)
        {
            cout << "Invalid claim amount" << endl;
            return;
        }
        for (int i = 0; i < policies.size(); i++)
        {
            if (policies[i]->getPolicyNumber() == PolicyID)
            {
                if (!policies[i]->isActive())
                {
                    cout << "Policy is inactive." << endl;
                    return;
                }

                if (amount > policies[i]->getCoverageAmount())
                {
                    cout << "Claim exceeds coverage amount." << endl;
                    return;
                }

                claims.push_back(Claim(claimID, PolicyID, amount));
                cout << "Claim submitted successfully." << endl;
                return;
            }
        }

        cout << "Policy does not exist." << endl;
    }

    void processClaim(int claimID, bool approve)
    {
        for (int i = 0; i < claims.size(); i++)
        {
            if (claims[i].getClaimID() == claimID)
            {
                if (approve)
                {
                    claims[i].approveClaim();
                }
                else
                {
                    claims[i].rejectClaim();
                }

                return;
            }
        }

        cout << "Claim does not exist." << endl;
    }
    void deactivatePolicy(int pNo)
    {
        for (int i = 0; i < policies.size(); i++)
        {
            if (policies[i]->getPolicyNumber() == pNo)
            {
                policies[i]->deactivatePolicy();
                cout << "Policy deactivated successfully." << endl;
                return;
            }
        }

        cout << "Policy does not exist." << endl;
    }

    void displayCustomers()
    {
        for (int i = 0; i < customers.size(); i++)
        {
            customers[i].displayCustomer();
        }
    }
    void displayPolicies()
    {
        for (int i = 0; i < policies.size(); i++)
        {
            policies[i]->displayPolicy();
        }
    }
    void displayClaims()
    {
        for (int i = 0; i < claims.size(); i++)
        {
            claims[i].displayClaim();
        }
    }
    ~InsuranceCompany()
    {
        for (int i = 0; i < policies.size(); i++)
        {
            delete policies[i];
        }
    }
};
int main()
{
     InsuranceCompany company;

    // Register customers
    company.registerCustomer(101, "Ali", "03001234567");
    company.registerCustomer(102, "Ahmed", "03111234567");

    // Duplicate customer
    company.registerCustomer(101, "Sara", "03221234567");

    // Issue policies
    company.issueLifePolicy(1001, 101, 100000, 30);
    company.issueVehiclePolicy(1002, 102, 80000, 50000);

    // Duplicate policy
    company.issueLifePolicy(1001, 102, 50000, 40);

    // Invalid coverage
    company.issueLifePolicy(1003, 101, -5000, 25);

    // Display records
    company.displayCustomers();
    company.displayPolicies();

    // Valid claim
    company.submitClaim(501, 1001, 20000);

    // Claim exceeds coverage
    company.submitClaim(502, 1001, 150000);

    // Duplicate claim
    company.submitClaim(501, 1001, 10000);

    // Invalid claim amount
    company.submitClaim(503, 1001, -500);

    // Approve claim
    company.processClaim(501, true);

    // Attempt to process again
    company.processClaim(501, false);

    // Deactivate policy
    company.deactivatePolicy(1002);

    // Claim against inactive policy
    company.submitClaim(504, 1002, 10000);

    // Display claims
    company.displayClaims();
    return 0;
}