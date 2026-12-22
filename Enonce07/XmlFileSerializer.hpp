#ifndef XMLFILESERIALIZER_HPP
#define XMLFILESERIALIZER_HPP

#include <iostream>
#include <fstream>
#include <string>
#include "XmlFileSerializerException.h"

template<typename T>
class XmlFileSerializer
{
private:
  std::fstream file;
  std::string  filename;
  char         mode;
  std::string  collectionName;

public:
  static const char READ;
  static const char WRITE;

  // Pas de constructeur par defaut, ni de copie, ni d'affectation (un seul lien par fichier)
  XmlFileSerializer() = delete;
  XmlFileSerializer(const XmlFileSerializer&) = delete;
  XmlFileSerializer& operator=(const XmlFileSerializer&) = delete;

  XmlFileSerializer(const std::string& fn, char m, const std::string& cn = "entities");
  ~XmlFileSerializer();

  std::string getFilename() const;
  std::string getCollectionName() const;
  bool isReadable() const;
  bool isWritable() const;

  void write(const T& val);
  T read();
};

template<typename T> const char XmlFileSerializer<T>::READ  = 'R';
template<typename T> const char XmlFileSerializer<T>::WRITE = 'W';

/////////////////////////////////////////////////////////////////////////////////////////////////
// Constructeur : ouvre le fichier selon le mode
/////////////////////////////////////////////////////////////////////////////////////////////////
template<typename T>
XmlFileSerializer<T>::XmlFileSerializer(const std::string& fn, char m, const std::string& cn)
  : filename(fn), mode(m)
{
  std::cout << ">>> Constructeur d'initialisation XmlFileSerializer <<<" << std::endl;

  if (mode == WRITE)
  {
    collectionName = cn;
    file.open(filename, std::ios::out);   // ecrase le fichier s'il existe deja
    file << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>" << std::endl;
    file << "<" << collectionName << ">" << std::endl;
  }
  else
  {
    file.open(filename, std::ios::in);
    if (!file.is_open())
      throw planning::XmlFileSerializerException("Fichier introuvable !", planning::XmlFileSerializerException::FILE_NOT_FOUND);

    std::string line;
    std::getline(file, line);   // entete XML : lue mais pas utilisee
    std::getline(file, line);   // balise de debut de collection : <nom>
    collectionName = line.substr(1, line.size() - 2);   // on retire '<' et '>'
  }
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// Destructeur : en ecriture, ferme la collection avec </nom>
/////////////////////////////////////////////////////////////////////////////////////////////////
template<typename T>
XmlFileSerializer<T>::~XmlFileSerializer()
{
  std::cout << ">>> Destructeur XmlFileSerializer <<<" << std::endl;
  if (mode == WRITE && file.is_open())
    file << "</" << collectionName << ">" << std::endl;
  if (file.is_open()) file.close();
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// Accesseurs
/////////////////////////////////////////////////////////////////////////////////////////////////
template<typename T> std::string XmlFileSerializer<T>::getFilename() const       { return filename; }
template<typename T> std::string XmlFileSerializer<T>::getCollectionName() const { return collectionName; }
template<typename T> bool XmlFileSerializer<T>::isReadable() const               { return mode == READ; }
template<typename T> bool XmlFileSerializer<T>::isWritable() const               { return mode == WRITE; }

/////////////////////////////////////////////////////////////////////////////////////////////////
// write : serialise val grace a l'operateur << de T (le endl est ajoute ici)
/////////////////////////////////////////////////////////////////////////////////////////////////
template<typename T>
void XmlFileSerializer<T>::write(const T& val)
{
  if (mode == READ)
    throw planning::XmlFileSerializerException("Ecriture interdite : le fichier est ouvert en lecture !", planning::XmlFileSerializerException::NOT_ALLOWED);
  file << val << std::endl;
}

/////////////////////////////////////////////////////////////////////////////////////////////////
// read : detecte la balise de fin, sinon revient en arriere et deserialise avec >> de T
/////////////////////////////////////////////////////////////////////////////////////////////////
template<typename T>
T XmlFileSerializer<T>::read()
{
  if (mode == WRITE)
    throw planning::XmlFileSerializerException("Lecture interdite : le fichier est ouvert en ecriture !", planning::XmlFileSerializerException::NOT_ALLOWED);

  std::streampos pos = file.tellg();
  std::string line;
  if (!(file >> line) || line == "</" + collectionName + ">")
    throw planning::XmlFileSerializerException("Fin du fichier atteinte !", planning::XmlFileSerializerException::END_OF_FILE);

  file.clear();
  file.seekg(pos);   // on revient en arriere : la ligne lue appartient a l'objet

  T val;
  file >> val;
  return val;
}

#endif
