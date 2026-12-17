#include "pch.h"
#include "DebugRenderer.h"
#include "AssetsManager.h"
#include "EngineContentIds.h"
#include "glew.h"

#include <unordered_map>

using Zephyrus::Assets::AssetsManager;

namespace Zephyrus::Render
{
	/// Represents the private implementation of the debug renderer.
	struct DebugRenderer::Impl 
	{
		Impl() = default;

		Render::IShader* mDebugVertex{ nullptr };
		/// The vertex shader that uses the color of the vertices.
		Render::IShader* mDebugVertexColorVertex{ nullptr };
		Render::IShader* mDebugFragment{ nullptr };
		/// The shader program that uses a single uniform color.
		Render::IShaderProgram* mDebugShaderProgram{ nullptr };
		/// The shader program that uses the color of the vertices.
		Render::IShaderProgram* mDebugVertexColorShaderProgram{ nullptr };
		Matrix4DRow mView = Matrix4DRow::Identity;
		Matrix4DRow mProj = Matrix4DRow::Identity;
		/// The vertices of the lines, indexed by group.
		std::unordered_map<unsigned, std::vector<float>> mLinesVertices;
		/// The vertices of the boxes, indexed by group.
		std::unordered_map<unsigned, std::vector<float>> mBoxesVertices;
		/// The vertices of the arrow lines, indexed by group.
		std::unordered_map<unsigned, std::vector<float>> mArrowLinesVertices;
		/// The vertices of the arrowheads, indexed by group.
		std::unordered_map<unsigned, std::vector<float>> mArrowTrianglesVertices;

		std::vector<Matrix4DRow> mBoxesWithMatrices; // deprecated

		/// The boxes drawn until they are removed.
		std::vector<Zephyrus::Debug::PersistentDebugBox> mPersistantBoxes;

		unsigned int mNbOfLineVertices{ 0u };
		unsigned int mNbOfBoxVertices{ 0u };

		unsigned int mNbOfArrowLineVertices{ 0u };
		unsigned int mNbOfArrowTriangleVertices{ 0u };

		unsigned int mDebugBoxForMatricesVao{ 0u }, mDebugBoxForMatricesVbo{ 0u }, mDebugBoxVao{ 0u }, mDebugBoxVbo{ 0u }, mDebugLineVao{ 0u }, mDebugLineVbo{ 0u };
		unsigned int mDebugArrowLineVao{ 0u }, mDebugArrowLineVbo{ 0u }, mDebugArrowTriangleVao{ 0u }, mDebugArrowTriangleVbo{ 0u };

		bool mDrawDebug{ true }, mDrawLines{ true }, mDrawBoxes{ true }, mDrawSelected{ false }, mDrawPersistantDebug{ true };

		bool mNeedRecomputeBoxesBuffer{ true };
		bool mNeedRecomputeLinesBuffer{ true };
		bool mNeedRecomputeArrowBuffer{ true };

		/// Creates the shaders and the buffers.
		void initialize(const Window& pWindow);
		/// Deletes the buffers.
		void deleteBuffers();
		/// Clears the debug elements.
		void unload();

		/// Flushes all the debug elements.
		void flushDebugElements();
		/// Flushes the debug lines.
		void flushDebugLines(int pIndex = -1);
		/// Flushes the debug boxes.
		void flushDebugBoxes(int pIndex = -1);
		/// Flushes the debug arrows.
		void flushDebugArrows(int pIndex = -1);

		/// Sets the uniforms of the debug shader program.
		void setUniforms(const Matrix4DRow& pWorldTransform, const Vector3D& pColor = Vector3D(1.0f, 0.7f, 0.0f));

		/// Draws the debug boxes made from world transforms.
		void drawDebugBoxesWithMatrices();
		/// Draws the debug boxes.
		void drawDebugBoxes();
		/// Draws the debug lines.
		void drawDebugLines();
		/// Draws the debug arrows.
		void drawDebugArrow();

		/// Draws all the debug elements.
		void drawDebug();
	};

	void DebugRenderer::Impl::initialize(const Window& pWindow)
	{
		glLineWidth(4);
		mDebugVertex = AssetsManager::GetInstance().LoadShader(SH_DEBUG_VERT, ShaderType::VERTEX);
		mDebugVertexColorVertex = AssetsManager::GetInstance().LoadShader(SH_DEBUG_VERTEX_COLOR_VERT, ShaderType::VERTEX);
		mDebugFragment = AssetsManager::GetInstance().LoadShader(SH_DEBUG_FRAG, ShaderType::FRAGMENT);
		mDebugShaderProgram = AssetsManager::GetInstance().LoadShaderProgram({ mDebugVertex, mDebugFragment }, "debugSP");
		mDebugVertexColorShaderProgram = AssetsManager::GetInstance().LoadShaderProgram({ mDebugVertexColorVertex, mDebugFragment }, "debugVertexColorSP");
		mView = Matrix4DRow::CreateLookAt(Vector3D(0, 0, 5), Vector3D::unitX, Vector3D::unitZ);
		mProj = Matrix4DRow::CreatePerspectiveFOV(70.0f, pWindow.GetDimensions().x, pWindow.GetDimensions().y, 0.01f, 10000.0f);

		// debug box for matrices Buffers
		glGenVertexArrays(1, &mDebugBoxForMatricesVao);
		glGenBuffers(1, &mDebugBoxForMatricesVbo);

		glBindVertexArray(mDebugBoxForMatricesVao);
		glBindBuffer(GL_ARRAY_BUFFER, mDebugBoxForMatricesVbo);
		glBufferData(GL_ARRAY_BUFFER, sizeof(Debug::BoxVertices), Debug::BoxVertices, GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (void*)0);
		glEnableVertexAttribArray(0);

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);

		// Debug line Buffers

		glGenVertexArrays(1, &mDebugLineVao);
		glGenBuffers(1, &mDebugLineVbo);

		glBindVertexArray(mDebugLineVao);
		glBindBuffer(GL_ARRAY_BUFFER, mDebugLineVbo);

		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);

		// Debug box Buffers

		glGenVertexArrays(1, &mDebugBoxVao);
		glGenBuffers(1, &mDebugBoxVbo);

		glBindVertexArray(mDebugBoxVao);
		glBindBuffer(GL_ARRAY_BUFFER, mDebugBoxVbo);

		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);

		// Debug arrow lines Buffers

		glGenVertexArrays(1, &mDebugArrowLineVao);
		glGenBuffers(1, &mDebugArrowLineVbo);

		glBindVertexArray(mDebugArrowLineVao);
		glBindBuffer(GL_ARRAY_BUFFER, mDebugArrowLineVbo);

		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);

		// Debug arrow triangle Buffers

		glGenVertexArrays(1, &mDebugArrowTriangleVao);
		glGenBuffers(1, &mDebugArrowTriangleVbo);

		glBindVertexArray(mDebugArrowTriangleVao);
		glBindBuffer(GL_ARRAY_BUFFER, mDebugArrowTriangleVbo);

		glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
	}

	void DebugRenderer::Impl::deleteBuffers()
	{
		glDeleteBuffers(1, &mDebugBoxForMatricesVbo);
		glDeleteVertexArrays(1, &mDebugBoxForMatricesVao);
		glDeleteBuffers(1, &mDebugLineVbo);
		glDeleteVertexArrays(1, &mDebugLineVao);
		glDeleteBuffers(1, &mDebugBoxVbo);
		glDeleteVertexArrays(1, &mDebugBoxVao);
		glDeleteBuffers(1, &mDebugArrowLineVbo);
		glDeleteVertexArrays(1, &mDebugArrowLineVao);
		glDeleteBuffers(1, &mDebugArrowTriangleVbo);
		glDeleteVertexArrays(1, &mDebugArrowTriangleVao);
	}

	void DebugRenderer::Impl::unload()
	{
		mLinesVertices.clear();
		mBoxesVertices.clear();
		mBoxesWithMatrices.clear();
		mPersistantBoxes.clear();
	}

	void DebugRenderer::Impl::flushDebugElements()
	{
		mBoxesVertices.clear();
		mBoxesWithMatrices.clear();
		mLinesVertices.clear();
		mArrowLinesVertices.clear();
		mArrowTrianglesVertices.clear();
		mNeedRecomputeBoxesBuffer = true;
		mNeedRecomputeLinesBuffer = true;
	}

	void DebugRenderer::Impl::flushDebugLines(int pIndex)
	{
		if (pIndex < 0)
		{
			for (auto& vector : mLinesVertices)
			{
				vector.second.clear();
			}
			mLinesVertices.clear();
			mNeedRecomputeLinesBuffer = true;
			return;
		}
		if (!mLinesVertices.contains(pIndex))
		{
			ZP_CORE_WARN("Trying to flush non existing debug lines.");
			return;
		}
		mLinesVertices[pIndex].clear();
		mNeedRecomputeLinesBuffer = true;
	}

	void DebugRenderer::Impl::flushDebugBoxes(int pIndex)
	{
		if (pIndex < 0)
		{
			for (auto& vector : mBoxesVertices)
			{
				vector.second.clear();
			}
			mBoxesVertices.clear();
			mBoxesWithMatrices.clear();
			mNeedRecomputeBoxesBuffer = true;
			return;
		}
		if (!mBoxesVertices.contains(pIndex))
		{
			ZP_CORE_WARN("Trying to flush non existing debug boxes.");
			return;
		}
		mBoxesVertices[pIndex].clear();
		mNeedRecomputeBoxesBuffer = true;
	}

	void DebugRenderer::Impl::flushDebugArrows(int pIndex)
	{
		if (pIndex < 0)
		{
			for (auto& vector : mArrowLinesVertices)
			{
				vector.second.clear();
			}
			for (auto& vector : mArrowTrianglesVertices)
			{
				vector.second.clear();
			}
			mArrowLinesVertices.clear();
			mArrowTrianglesVertices.clear();

			mNeedRecomputeArrowBuffer = true;
			return;
		}
		if (!mArrowLinesVertices.contains(pIndex) || !mArrowTrianglesVertices.contains(pIndex))
		{
			ZP_CORE_WARN("Trying to flush non existing debug arrows.");
			return;
		}
		mArrowLinesVertices[pIndex].clear();
		mArrowTrianglesVertices[pIndex].clear();
		mNeedRecomputeArrowBuffer = true;
	}

	void DebugRenderer::Impl::setUniforms(const Matrix4DRow& pWorldTransform, const Vector3D& pColor)
	{
		mDebugShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
		mDebugShaderProgram->SetMatrix4Row("uWorldTransform", pWorldTransform);
		mDebugShaderProgram->SetVector3f("uColor", pColor);
	}

	void DebugRenderer::Impl::drawDebugBoxes()
	{
		if (mNeedRecomputeBoxesBuffer)
		{
			glBindVertexArray(mDebugBoxVao);
			glBindBuffer(GL_ARRAY_BUFFER, mDebugBoxVbo);

			std::vector<float> Vertices;
			for (auto& vector : mBoxesVertices)
			{
				Vertices.insert(Vertices.end(), vector.second.begin(), vector.second.end());
			}

			mNbOfBoxVertices = static_cast<unsigned>(Vertices.size() / 6);

			glBufferData(GL_ARRAY_BUFFER, Vertices.size() * sizeof(float), Vertices.data(), GL_DYNAMIC_DRAW);

			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

			glBindBuffer(GL_ARRAY_BUFFER, 0);
			mNeedRecomputeBoxesBuffer = false;
		}

		glBindVertexArray(mDebugBoxVao);
		mDebugVertexColorShaderProgram->Use();

		auto wt = Matrix4DRow::Identity;
		mDebugVertexColorShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
		mDebugVertexColorShaderProgram->SetMatrix4Row("uWorldTransform", wt);
		glDrawArrays(GL_LINES, 0, mNbOfBoxVertices);
		glBindVertexArray(0);
	}

	void DebugRenderer::Impl::drawDebugLines()
	{
		if (mNeedRecomputeLinesBuffer)
		{
			glBindVertexArray(mDebugLineVao);
			glBindBuffer(GL_ARRAY_BUFFER, mDebugLineVbo);

			std::vector<float> Vertices;
			for (auto& vector : mLinesVertices)
			{
				Vertices.insert(Vertices.end(), vector.second.begin(), vector.second.end());
			}

			mNbOfLineVertices = static_cast<unsigned>(Vertices.size() / 6);

			glBufferData(GL_ARRAY_BUFFER, Vertices.size() * sizeof(float), Vertices.data(), GL_DYNAMIC_DRAW);

			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

			glBindBuffer(GL_ARRAY_BUFFER, 0);
			mNeedRecomputeLinesBuffer = false;
		}

		glBindVertexArray(mDebugLineVao);
		mDebugVertexColorShaderProgram->Use();

		auto wt = Matrix4DRow::Identity;
		mDebugVertexColorShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
		mDebugVertexColorShaderProgram->SetMatrix4Row("uWorldTransform", wt);
		glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(mNbOfLineVertices));
		glBindVertexArray(0);
	}

	void DebugRenderer::Impl::drawDebugArrow()
	{
		if (mNeedRecomputeArrowBuffer)
		{
			glBindVertexArray(mDebugArrowLineVao);
			glBindBuffer(GL_ARRAY_BUFFER, mDebugArrowLineVbo);

			std::vector<float> LineVertices;
			for (auto& vector : mArrowLinesVertices)
			{
				LineVertices.insert(LineVertices.end(), vector.second.begin(), vector.second.end());
			}

			mNbOfArrowLineVertices = static_cast<unsigned>(LineVertices.size() / 6);

			glBufferData(GL_ARRAY_BUFFER, LineVertices.size() * sizeof(float), LineVertices.data(), GL_DYNAMIC_DRAW);

			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

			glBindBuffer(GL_ARRAY_BUFFER, 0);

			glBindVertexArray(mDebugArrowTriangleVao);

			glBindBuffer(GL_ARRAY_BUFFER, mDebugArrowTriangleVbo);

			std::vector<float> TriangleVertices;
			for (auto& vector : mArrowTrianglesVertices)
			{
				TriangleVertices.insert(TriangleVertices.end(), vector.second.begin(), vector.second.end());
			}

			mNbOfArrowTriangleVertices = static_cast<unsigned>(TriangleVertices.size() / 6);

			glBufferData(GL_ARRAY_BUFFER, TriangleVertices.size() * sizeof(float), TriangleVertices.data(), GL_DYNAMIC_DRAW);

			glEnableVertexAttribArray(0);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
			glEnableVertexAttribArray(1);
			glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(sizeof(GLfloat) * 3));

			glBindBuffer(GL_ARRAY_BUFFER, 0);
			mNeedRecomputeArrowBuffer = false;
		}

		glBindVertexArray(mDebugArrowLineVao);
		mDebugVertexColorShaderProgram->Use();

		auto wt = Matrix4DRow::Identity;
		mDebugVertexColorShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
		mDebugVertexColorShaderProgram->SetMatrix4Row("uWorldTransform", wt);
		glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(mNbOfArrowLineVertices));
		glBindVertexArray(0);

		glBindVertexArray(mDebugArrowTriangleVao);
		mDebugVertexColorShaderProgram->Use();

		mDebugVertexColorShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
		mDebugVertexColorShaderProgram->SetMatrix4Row("uWorldTransform", wt);
		glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(mNbOfArrowTriangleVertices));
		glBindVertexArray(0);
	}

	void DebugRenderer::Impl::drawDebug()
	{
		glEnable(GL_DEPTH_TEST);
		glLineWidth(2);
		if (mDrawDebug) {
			if (mDrawLines && !mLinesVertices.empty())
			{
				drawDebugLines();
			}
			if (mDrawBoxes)
			{
				drawDebugBoxes();
				
				drawDebugBoxesWithMatrices();
			}
		}
		if (mDrawPersistantDebug && !mPersistantBoxes.empty())
		{
			glBindVertexArray(mDebugBoxForMatricesVao);
			mDebugShaderProgram->Use();
			for (const auto& box : mPersistantBoxes)
			{
				Matrix4DRow wt = box.WorldTransform;

				glLineWidth((GLfloat)box.LineWidth);

				mDebugShaderProgram->SetMatrix4Row("uWorldTransform", wt);
				mDebugShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
				mDebugShaderProgram->SetVector3f("uColor", box.Color);

				glDrawArrays(GL_LINES, 0, 24);
			}
		}

		drawDebugArrow();

		glDisable(GL_DEPTH_TEST);
	}

	void DebugRenderer::Impl::drawDebugBoxesWithMatrices()
	{
		if (mBoxesWithMatrices.empty())
			return;

		glBindVertexArray(mDebugBoxForMatricesVao);
		mDebugShaderProgram->Use();
		for (const auto& box : mBoxesWithMatrices)
		{
			Matrix4DRow wt = box;

			wt = Matrix4DRow::CreateScale(box.GetScale() * 2);
			wt *= Matrix4DRow::CreateFromQuaternion(box.GetRotation());
			wt *= Matrix4DRow::CreateTranslation(box.GetTranslation());

			mDebugShaderProgram->SetMatrix4Row("uWorldTransform", wt);
			mDebugShaderProgram->SetMatrix4Row("uViewProj", mView * mProj);
			mDebugShaderProgram->SetVector3f("uColor", Vector3D(0, 1, 0));

			glDrawArrays(GL_LINES, 0, 24);
		}
	}

	DebugRenderer::DebugRenderer()
		: mImpl(std::make_unique<Impl>())
	{
	}

	DebugRenderer::~DebugRenderer()
	{
		mImpl->deleteBuffers();
		mImpl->unload();
	}

	void DebugRenderer::Initialize(const Window& pWindow)
	{
		mImpl->initialize(pWindow);
	}

	void DebugRenderer::Unload()
	{
		mImpl->unload();
	}

	void DebugRenderer::Draw(IRenderer& pRenderer)
	{
		mImpl->drawDebug();
	}

	void DebugRenderer::AddDebugLine(const Zephyrus::Debug::DebugLine& pLine, int index)
	{
		unsigned vectorIndex = 0;
		if (index > 0)
		{
			vectorIndex = index;
		}
		auto& vector = mImpl->mLinesVertices[vectorIndex];

		vector.push_back(pLine.Start.x);
		vector.push_back(pLine.Start.y);
		vector.push_back(pLine.Start.z);

		vector.push_back(pLine.Color.x);
		vector.push_back(pLine.Color.y);
		vector.push_back(pLine.Color.z);

		vector.push_back(pLine.End.x);
		vector.push_back(pLine.End.y);
		vector.push_back(pLine.End.z);

		vector.push_back(pLine.Color.x);
		vector.push_back(pLine.Color.y);
		vector.push_back(pLine.Color.z);

		mImpl->mNeedRecomputeLinesBuffer = true;
	}

	void DebugRenderer::AddDebugBox(const Matrix4DRow& pWorldTransform)
	{
		mImpl->mBoxesWithMatrices.push_back(pWorldTransform);
	}

	void DebugRenderer::AddDebugBox(const Zephyrus::Debug::DebugBox& pBox, int index)
	{
		unsigned vectorIndex = 0;
		if (index > 0)
		{
			vectorIndex = index;
		}
		auto& vector = mImpl->mBoxesVertices[vectorIndex];

		auto v = pBox.GetBoxVertices();
		vector.insert(vector.end(), v.begin(), v.end());
		mImpl->mNeedRecomputeBoxesBuffer = true;
	}

	void DebugRenderer::AddDebugArrow(const Zephyrus::Debug::Debug2DArrow& pBox, int index)
	{
		unsigned vectorIndex = 0;
		if (index > 0)
		{
			vectorIndex = index;
		}
		auto& vectorLine = mImpl->mArrowLinesVertices[vectorIndex];
		auto v1 = pBox.GetLineVertices();
		vectorLine.insert(vectorLine.end(), v1.begin(), v1.end());

		auto& vectorTriangle = mImpl->mArrowTrianglesVertices[vectorIndex];
		auto v2 = pBox.GetTriangleVertices();
		vectorTriangle.insert(vectorTriangle.end(), v2.begin(), v2.end());

		mImpl->mNeedRecomputeArrowBuffer = true;
	}

	void DebugRenderer::AddPersistantDebugBox(const Zephyrus::Debug::PersistentDebugBox& pBox)
	{
		mImpl->mPersistantBoxes.push_back(pBox);
	}

	void DebugRenderer::RemovePersistantDebugBox(const Zephyrus::Debug::PersistentDebugBox& pBox)
	{
		std::erase(mImpl->mPersistantBoxes, pBox);
	}

	void DebugRenderer::DrawSelectedBox(const Matrix4DRow& pWorldTransform)
	{
		glLineWidth(2);
		glBindVertexArray(mImpl->mDebugBoxForMatricesVao);

		mImpl->mDebugShaderProgram->Use();

		Matrix4DRow wt = pWorldTransform;

		wt = Matrix4DRow::CreateScale(pWorldTransform.GetScale() * 2);
		wt *= Matrix4DRow::CreateFromQuaternion(pWorldTransform.GetRotation());
		wt *= Matrix4DRow::CreateTranslation(pWorldTransform.GetTranslation());

		mImpl->setUniforms(wt, Vector3D(1.0f, 0.7f, 0.0f));

		glDrawArrays(GL_LINES, 0, 24);
		glLineWidth(4);
	}

	void DebugRenderer::SetViewMatrix(const Matrix4DRow& pViewMatrix)
	{
		mImpl->mView = pViewMatrix;
	}

	void DebugRenderer::SetProjMatrix(const Matrix4DRow& pProjMatrix)
	{
		mImpl->mProj = pProjMatrix;
	}

	void DebugRenderer::FlushDebugElements()
	{
		mImpl->flushDebugElements();
	}

	void DebugRenderer::FlushDebugLines(int pIndex)
	{
		mImpl->flushDebugLines(pIndex);
	}

	void DebugRenderer::FlushDebugBoxes(int pIndex)
	{
		mImpl->flushDebugBoxes(pIndex);
	}

	void DebugRenderer::FlushDebugArrows(int pIndex)
	{
		mImpl->flushDebugArrows(pIndex);
	}

	void DebugRenderer::SetDrawDebug(bool pDraw)
	{
		mImpl->mDrawDebug = pDraw;
	}

	void DebugRenderer::SetDrawLines(bool pDraw)
	{
		mImpl->mDrawLines = pDraw;
	}

	void DebugRenderer::SetDrawBoxes(bool pDraw)
	{
		mImpl->mDrawBoxes = pDraw;
	}

	void DebugRenderer::SetDrawSelected(bool pDraw)
	{
		mImpl->mDrawSelected = pDraw;
	}
}