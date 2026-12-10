#include "Precompiled.h"
#include "TextureManager.h"

using namespace BlitzEngine;
using namespace BlitzEngine::Graphics;

namespace
{
	std::unique_ptr<TextureManager> sTextureManager;
}

void TextureManager::StaticInitialize(const std::filesystem::path& rootDirectory)
{
	ASSERT(sTextureManager == nullptr, "TextureManager: already initialized");
	sTextureManager = std::make_unique<TextureManager>();
	sTextureManager->mRootDirectory = rootDirectory;
}

void TextureManager::StaticTerminate()
{
	sTextureManager.reset();
}

TextureManager* TextureManager::Get()
{
	ASSERT(sTextureManager != nullptr, "TextureManager: not initialized");
	return sTextureManager.get();
}

TextureManager::~TextureManager()
{
	ASSERT(mTextures.empty(), "TextureManager: some textures were never released");
}

void TextureManager::SetRootDirectory(const std::filesystem::path& root)
{
	mRootDirectory = root;
}

TextureId TextureManager::LoadTexture(const std::filesystem::path& fileName, bool useRootDir)
{
	const TextureId id = std::hash<std::wstring>{}(fileName.generic_wstring());

	auto [iter, inserted] = mTextures.try_emplace(id);
	if (inserted)
	{
		iter->second.texture = std::make_unique<Texture>();
		iter->second.texture->Initialize(useRootDir ? (mRootDirectory / fileName) : fileName);
	}
	++iter->second.refCount;
	return id;
}

const Texture* TextureManager::GetTexture(TextureId id)
{
	auto iter = mTextures.find(id);
	return (iter != mTextures.end()) ? iter->second.texture.get() : nullptr;
}

void TextureManager::ReleaseTexture(TextureId id)
{
	auto iter = mTextures.find(id);
	if (iter == mTextures.end())
	{
		return;
	}

	if (--iter->second.refCount == 0)
	{
		iter->second.texture->Terminate();
		mTextures.erase(iter);
	}
}

void TextureManager::BindPS(TextureId id, uint32_t slot) const
{
	auto iter = mTextures.find(id);
	if (iter != mTextures.end())
	{
		iter->second.texture->BindPS(slot);
	}
}

void TextureManager::BindVS(TextureId id, uint32_t slot) const
{
	auto iter = mTextures.find(id);
	if (iter != mTextures.end())
	{
		iter->second.texture->BindVS(slot);
	}
}
